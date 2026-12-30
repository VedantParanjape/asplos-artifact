#!/usr/bin/env python3
"""
Bridge script called by the C++ CoyoteVectorizer pass.

Reads a serialized circuit in three-address format, builds a CompilerV2,
runs Python Coyote vectorization, and writes the schedule as JSON.

Circuit format (read from file):
    INPUT_GROUP var1 var2 var3 ...
    LOAD <dest_reg> <var_name>
    OP <dest_reg> <lhs_reg> <rhs_reg> <op_symbol>
    FORCE_LANE <var_name> <lane>   (optional, repeatable)
    WARP_SIZE <n>                  (optional; pins min warp width)
"""

import os
import subprocess
import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).parent.resolve()

# --- All imports below run inside the venv ---

import argparse
import json
from collections import defaultdict

sys.path.insert(0, str(SCRIPT_DIR))

from coyote.coyote_ast import CompilerV2, Var, Op, Instr, Atom
from coyote.vectorize_circuit import vectorize, CodeObject
from coyote.codegen import (
    VecRotInstr, VecOpInstr, VecLoadInstr, VecConstInstr, VecBlendInstr
)


def parse_circuit(circuit_text: str):
    """Parse the serialized circuit format into a CompilerV2 object."""
    lines = circuit_text.strip().split('\n')

    input_groups = []
    instructions = []  # (dest_reg, lhs, rhs, op)
    force_lanes = {}   # var_name -> forced lane
    warp_size = 0      # 0 = let Coyote choose; >0 = minimum warp width

    for line in lines:
        line = line.strip()
        if not line:
            continue

        parts = line.split()
        if parts[0] == 'INPUT_GROUP':
            input_groups.append(set(parts[1:]))
        elif parts[0] == 'LOAD':
            dest_reg = int(parts[1])
            var_name = parts[2]
            instructions.append(('LOAD', dest_reg, var_name))
        elif parts[0] == 'FORCE_LANE':
            var_name = parts[1]
            lane = int(parts[2])
            force_lanes[var_name] = lane
        elif parts[0] == 'WARP_SIZE':
            warp_size = int(parts[1])
        elif parts[0] == 'OP':
            dest_reg = int(parts[1])
            lhs = parts[2]
            rhs = parts[3]
            op = parts[4]
            instructions.append(('OP', dest_reg, lhs, rhs, op))

    # Build CompilerV2 with matching register numbering
    comp = CompilerV2(input_groups, allow_replicating='all',
                      force_lanes=force_lanes)

    # We need to manually build comp.code to match the register IDs from C++
    reg_to_atom = {}

    for instr_data in instructions:
        if instr_data[0] == 'LOAD':
            _, dest_reg, var_name = instr_data
            comp.next_temp = max(comp.next_temp, dest_reg)
            comp.code.append(Instr(dest_reg, Atom(var_name), Atom(var_name), '~'))
            comp.loaded_regs[var_name].add(dest_reg)
            reg_to_atom[dest_reg] = Atom(dest_reg)

        elif instr_data[0] == 'OP':
            _, dest_reg, lhs, rhs, op = instr_data
            comp.next_temp = max(comp.next_temp, dest_reg)

            # Resolve operands
            if lhs.isdigit() or (lhs.startswith('-') and lhs[1:].isdigit()):
                lhs_atom = Atom(int(lhs))
            else:
                lhs_atom = Atom(lhs)

            if rhs.isdigit() or (rhs.startswith('-') and rhs[1:].isdigit()):
                rhs_atom = Atom(int(rhs))
            else:
                rhs_atom = Atom(rhs)

            comp.code.append(Instr(dest_reg, lhs_atom, rhs_atom, op))
            reg_to_atom[dest_reg] = Atom(dest_reg)

            # Build dependency info
            deps = set()
            if isinstance(lhs_atom.val, int):
                deps.add(lhs_atom.val)
                if lhs_atom.val in comp.dependences:
                    deps |= comp.dependences[lhs_atom.val]
            if isinstance(rhs_atom.val, int):
                deps.add(rhs_atom.val)
                if rhs_atom.val in comp.dependences:
                    deps |= comp.dependences[rhs_atom.val]
            comp.dependences[dest_reg] = deps

    return comp, warp_size


def count_costs(code_obj):
    """Count HE operation costs from a CodeObject."""
    costs = {
        'rotations': 0,
        'blends': 0,
        'ct_ct_muls': 0,
        'pt_ct_muls': 0,
        'adds': 0,
        'loads': 0,
        'total_instructions': len(code_obj.instructions),
    }
    for instr in code_obj.instructions:
        if isinstance(instr, VecRotInstr):
            costs['rotations'] += 1
        elif isinstance(instr, VecBlendInstr):
            costs['blends'] += 1
            n = len(instr.vals)
            costs['pt_ct_muls'] += n
            costs['adds'] += n - 1
        elif isinstance(instr, VecOpInstr):
            if instr.op == '*':
                costs['ct_ct_muls'] += 1
            elif instr.op in ('+', '-'):
                costs['adds'] += 1
        elif isinstance(instr, VecLoadInstr):
            costs['loads'] += 1
    return costs


def main():
    parser = argparse.ArgumentParser(
        description='Run Python Coyote from serialized circuit'
    )
    parser.add_argument('input', help='Circuit file from C++ pass')
    parser.add_argument('--output', '-o', required=True,
                        help='Output JSON file')
    parser.add_argument('--rounds', type=int, default=200)
    parser.add_argument('--verbose', '-v', action='store_true')
    args = parser.parse_args()

    print(f"Reading circuit from {args.input}...")
    circuit_text = Path(args.input).read_text()
    comp, warp_size = parse_circuit(circuit_text)

    print(f"Parsed {len(comp.code)} instructions")
    print(f"Input groups: {comp.input_groups}")
    print(f"Force lanes: {comp.force_lanes}")
    print(f"Min warp size: {warp_size}")
    for instr in comp.code:
        print(f"  {instr}")

    # Run Python Coyote
    code_obj = vectorize(comp, search_rounds=args.rounds,
                        #  force_warp_size=warp_size
                         )
    costs = count_costs(code_obj)

    print(f"\nVectorized code:")
    for instr in code_obj.instructions:
        print(f"  {instr}")
    print(f"\nCosts: {costs}")

    result = {
        'lanes': code_obj.lanes,
        'alignment': code_obj.alignment,
        'warp_size': code_obj.vector_width,
        'max_rotation': code_obj.max_rotation,
        'min_rotation': code_obj.min_rotation,
        'instructions': [str(i) for i in code_obj.instructions],
        'costs': costs,
        'scalar_code': [str(i) for i in comp.code],
    }

    Path(args.output).write_text(json.dumps(result, indent=2))
    if args.verbose:
        print(f"Written to {args.output}")


if __name__ == '__main__':
    main()
