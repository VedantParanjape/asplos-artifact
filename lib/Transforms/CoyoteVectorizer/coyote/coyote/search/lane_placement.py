from math import exp
from random import randint, random
import networkx as nx
from collections import defaultdict


def wrap_rotations(span, max_lanes=None):
    """Wrap rotations to be within the range of [0, max_lanes)"""
    # if max_lanes is not None:
    #     return (span + max_lanes) % max_lanes
    return span

def rotation_cost(graph: nx.DiGraph, max_lanes=None, debug=False):
    spans: dict[int, set[int]] = defaultdict(set)
    for v1, v2 in graph.edges:
        span = graph.nodes[v2]['column'] - graph.nodes[v1]['column']
        if span == 0:
            continue
        span = wrap_rotations(span, max_lanes)
        src = graph.nodes[v1]['epoch']
        spans[src].add(span)

    cost = sum(map(len, spans.values()))
    if debug:
        print(f'Spans: {spans}; {cost}')

    return cost, spans


class BlendCostHelper:
    """Precomputes static structure so blend_cost is fast during SA."""

    def __init__(self, graph: nx.DiGraph):
        instrs = graph.graph.get('instrs', {})
        # Map register -> containing node (static, doesn't change during SA)
        self.reg_to_node: dict[int, tuple] = {}
        for node in graph.nodes:
            for reg in node:
                self.reg_to_node[reg] = node

        # Group nodes by epoch (static, SA only changes columns)
        self.epochs: dict[int, list] = defaultdict(list)
        for node in graph.nodes:
            self.epochs[graph.nodes[node]['epoch']].append(node)

        # Precompute per-epoch operand structure:
        # For each epoch, list of (consumer_node, operand_node, side) tuples
        # side: 'L' or 'R'
        self.epoch_operands: dict[int, list[tuple[tuple, tuple, str]]] = defaultdict(list)
        for epoch, nodes in self.epochs.items():
            for node in nodes:
                for reg in node:
                    if reg not in instrs:
                        continue
                    instr = instrs[reg]
                    if instr.op == '~':
                        continue
                    if instr.lhs.reg:
                        lhs_node = self.reg_to_node.get(instr.lhs.val)
                        if lhs_node is not None:
                            self.epoch_operands[epoch].append((node, lhs_node, 'L'))
                    if instr.rhs.reg:
                        rhs_node = self.reg_to_node.get(instr.rhs.val)
                        if rhs_node is not None:
                            self.epoch_operands[epoch].append((node, rhs_node, 'R'))

    def cost(self, graph: nx.DiGraph) -> int:
        total = 0
        for epoch, operands in self.epoch_operands.items():
            left_sources: set[tuple[int, int]] = set()
            right_sources: set[tuple[int, int]] = set()
            for consumer_node, prod_node, side in operands:
                consumer_col = graph.nodes[consumer_node]['column']
                prod_epoch = graph.nodes[prod_node]['epoch']
                shift = consumer_col - graph.nodes[prod_node]['column']
                if side == 'L':
                    left_sources.add((prod_epoch, shift))
                else:
                    right_sources.add((prod_epoch, shift))
            total += max(len(left_sources) - 1, 0) + max(len(right_sources) - 1, 0)
        return total

def permute(graph, num_cols, num_epochs, max_lanes=None):
    """Propose a swap-or-move of nodes between two column positions.

    Both n1 and n2 sample uniformly from [0, max_lanes). If n1 lands on a
    currently-empty column, n2 is redirected to a populated column so at
    least one side of the swap has content — this makes the proposal a
    one-way move into an unused lane (how SA explores wider layouts). The
    epoch subset is restricted to epochs where at least one of n1, n2 has
    nodes, guaranteeing s1 ∪ s2 is non-empty by construction.

    max_lanes defaults to num_cols, which preserves legacy behavior when
    no wider budget is provided.
    """
    if max_lanes is None:
        max_lanes = num_cols

    # Precompute per-column epoch coverage in one pass.
    col_epochs: dict[int, set[int]] = defaultdict(set)
    for n, d in graph.nodes(data=True):
        col_epochs[d['column']].add(d['epoch'])
    populated_cols = [c for c, eps in col_epochs.items() if eps]

    n1 = randint(0, max_lanes - 1)
    n2 = randint(0, max_lanes - 1)

    # If n1 landed on an empty column, redirect n2 to a populated one so at
    # least one side of the swap has content. The move then becomes a
    # one-way migration from n2 into n1's empty lane. Because populated_cols
    # excludes n1 in this branch, the resulting n2 automatically differs.
    if not col_epochs[n1]:
        n2 = populated_cols[randint(0, len(populated_cols) - 1)]

    # Resample n2 until it differs from n1. Expected iterations ≈ 1 for any
    # reasonable max_lanes ≥ 2 (caller short-circuits num_cols == 1).
    while n2 == n1:
        n2 = randint(0, max_lanes - 1)

    # Epoch subset restricted to epochs where at least one of n1, n2 has
    # nodes. The 50% random filter with fallback to a single epoch keeps
    # the subset non-empty by construction.
    active_epochs = col_epochs[n1] | col_epochs[n2]
    epochs = {ep for ep in active_epochs if random() < 0.5} or {min(active_epochs)}

    s1 = {n for n, d in graph.nodes(data=True) if d['column'] == n1 and d['epoch'] in epochs}
    s2 = {n for n, d in graph.nodes(data=True) if d['column'] == n2 and d['epoch'] in epochs}

    return s1, s2, n1, n2

def greedy_forced_reduction_seed(graph: nx.DiGraph, force_lanes: dict[int, int]):
    """Directly place free nodes for a fully-forced reduction, instead of leaving
    the random-swap SA to rediscover it.

    In the fully-forced ("0 quotient-SA") case every input column is pinned and
    only the results/intermediates are free. Random pairwise-swap SA reaches the
    trivial optimum for small nodes but not large ones (e.g. mm16x16's 512->256
    last-level reduction lands at ~302 distinct spans instead of ~1). The optimum
    is analytic: put each free node at its lowest producer's *forced lane*, so
    every producer->consumer span collapses to a single uniform value.

    Only fires when every free node's producers are all force-pinned (a flat
    forced reduction) and the resulting per-epoch assignment is injective /
    conflict-free with the pinned nodes; otherwise it leaves the graph untouched
    so the SA runs exactly as before (leaf multiply, chained reductions, etc).
    Used as a *seed* -- lane_placement keeps the best solution it sees, so this
    can only help and never regresses other cases. Returns True if applied.
    """
    fixed = set(force_lanes.keys())
    free = [n for n in graph.nodes if not set(n).intersection(fixed)]
    if not free:
        return False
    # occupancy of nodes we will NOT move (pinned / non-free), per (epoch, col)
    pinned_slots = {(graph.nodes[n]['epoch'], graph.nodes[n]['column'])
                    for n in graph.nodes if set(n).intersection(fixed)}

    def prod_lane(p):
        # Target the producer's *forced lane*, not graph.nodes[p]['column']:
        # nx_columnize compresses distinct forced lanes into a smaller column
        # space (e.g. mm16x16's 256 distinct input lanes collapse to 154 graph
        # columns), which makes the naive placement collide. force_lanes is
        # keyed by reg; a producer node is an iterable of regs.
        vals = [force_lanes[r] for r in p if r in force_lanes]
        return min(vals) if vals else graph.nodes[p]['column']

    targets = {}
    for c in free:
        prods = [p for p, _ in graph.in_edges(c)]
        # require producers, and ALL of them force-pinned (flat forced reduction)
        if not prods or not all(set(p) & fixed for p in prods):
            return False
        targets[c] = min(prod_lane(p) for p in prods)
    # per-epoch conflict check: injective among free nodes and disjoint from pinned
    seen = set()
    for c, col in targets.items():
        key = (graph.nodes[c]['epoch'], col)
        if key in seen or key in pinned_slots:
            return False
        seen.add(key)
    for c, col in targets.items():
        graph.nodes[c]['column'] = col
    return True


def lane_placement(graph: nx.DiGraph, force_lanes: dict[int, int], t=10, beta=0.05, rounds=10000, blend_weight=1.0, max_lanes=None):
    """SA over column assignments.

    max_lanes: lane budget for exploration. When None or <= num_cols,
      permute samples in the existing column range (legacy behavior). When
      larger, permute can also propose moves into currently unused lanes.
    """
    blend_helper = BlendCostHelper(graph)
    # Seed the SA with the analytic placement for fully-forced reductions. This
    # is a no-op (returns False) for every other node type, leaving SA unchanged.
    applied = greedy_forced_reduction_seed(graph, force_lanes)
    rot_cost, _ = rotation_cost(graph, max_lanes=max_lanes)
    bl_cost = blend_helper.cost(graph)
    current = rot_cost + blend_weight * bl_cost
    num_cols = 1 + max(d for _, d in graph.nodes(data='column')) # type: ignore
    num_epochs = 1 + max(d for _, d in graph.nodes(data='epoch')) # type: ignore

    if num_cols == 1:
        return current

    # When the seed applied it is the analytic ROTATION optimum. SA minimizes a
    # blend-weighted combined cost and can trade rotations back in (which costs
    # more at runtime than the blends it saves), and "keep best" tracks that
    # combined cost -- so it does not protect rotations. Snapshot the seed and,
    # after SA, keep SA only if it is strictly better lexicographically by
    # (rotations, blends): never regress rotations below the analytic optimum,
    # but still accept an SA placement that cuts blends at equal rotations.
    seed_graph = nx.DiGraph(graph) if applied else None
    seed_rot, seed_bl = (rot_cost, bl_cost) if applied else (None, None)

    best_cost = current
    best_graph = nx.DiGraph(graph)

    for i in range(rounds):
        # update temperature
        t /= (1 + t * beta)

        # generate candidate solution
        s1, s2, n1, n2 = permute(graph, num_cols, num_epochs, max_lanes)
        # disallow changing lanes which have already been fixed
        fixed = set(force_lanes.keys())
        s1 = {n for n in s1 if not set(n).intersection(fixed)}
        s2 = {n for n in s2 if not set(n).intersection(fixed)}
        # apply permutation
        graph.add_nodes_from(s1, column=n2)
        graph.add_nodes_from(s2, column=n1)

        new_rot, _ = rotation_cost(graph, max_lanes=max_lanes)
        new_bl = 0
        if i % 10 == 0:
            new_bl = blend_helper.cost(graph)
        new_cost = new_rot + blend_weight * new_bl

        if new_cost < current or random() < exp((current - new_cost) / t):
            current = new_cost
        else:
            graph.add_nodes_from(s1, column=n1)
            graph.add_nodes_from(s2, column=n2)

        if current < best_cost:
            best_cost = current
            best_graph = nx.DiGraph(graph)

    graph.update(best_graph)
    # Lexicographic (rotations, blends) floor: keep SA only if strictly better
    # than the analytic seed; otherwise fall back to the seed.
    if applied:
        sa_rot, _ = rotation_cost(graph, max_lanes=max_lanes)
        sa_bl = blend_helper.cost(graph)
        if (sa_rot, sa_bl) >= (seed_rot, seed_bl):
            graph.update(seed_graph)
            return seed_rot + blend_weight * seed_bl
    return best_cost
