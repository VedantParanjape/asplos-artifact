#!/usr/bin/env python3
"""Figures for the evaluation.

Produces two PDFs under results/ from what run-evaluation.sh wrote:

  runtime-speedup.pdf  (the RQ1 runtime figure) -- per Table-1 kernel, the
      runtime speedup of Biscotti over the fully-inlined Baseline (and over the
      stock-Coyote baseline where it ran). Built from results.tsv.

  scalability.pdf      (the RQ2 scalability figure) -- compile time vs problem
      size per kernel family, Biscotti vs the fully-inlined Baseline, on a log
      scale. Built from the sibling compiletime.tsv; baselines that hit the
      timeout are simply absent (the paper's missing points).

Variant labels match run-evaluation.sh: biscotti (hoisted), baseline
(fully-inlined, modified Coyote), baseline-stock (fully-inlined, stock Coyote).

Usage: plot-speedup.py [results/results.tsv]
"""
import csv, os, re, sys


def _load(path):
    with open(path) as f:
        return list(csv.DictReader(f, delimiter="\t"))


def _size(kernel):
    m = re.findall(r"\d+", kernel)
    return int(m[0]) if m else None


def runtime_figure(plt, res_tsv, out):
    rows = {}
    for r in _load(res_tsv):
        m = r.get("mean_ms", "").strip()
        rows.setdefault((r["suite"], r["kernel"]), {})[r["variant"]] = (
            float(m) if (m and r["status"] == "OK") else None)

    labels, sp_base, sp_stock = [], [], []
    for (suite, kernel), v in sorted(rows.items()):
        h = v.get("biscotti")
        if not h:
            continue
        base, stock = v.get("baseline"), v.get("baseline-stock")
        if not base and not stock:
            continue
        labels.append(f"{suite}/{kernel}")
        sp_base.append(base / h if base else 0.0)
        sp_stock.append(stock / h if stock else 0.0)

    if not labels:
        print("runtime: no completed biscotti+baseline pairs; skipping.",
              file=sys.stderr)
        return

    x = range(len(labels))
    w = 0.38
    fig, ax = plt.subplots(figsize=(max(6, 0.6 * len(labels)), 4))
    ax.bar([i - w / 2 for i in x], sp_base, w, label="vs baseline")
    ax.bar([i + w / 2 for i in x], sp_stock, w, label="vs baseline (stock Coyote)")
    ax.axhline(1.0, color="k", lw=0.8, ls="--")
    ax.set_xticks(list(x))
    ax.set_xticklabels(labels, rotation=45, ha="right")
    ax.set_ylabel("runtime speedup (x)")
    ax.set_title("Biscotti runtime speedup over the fully-inlined baseline")
    ax.legend()
    fig.tight_layout()
    fig.savefig(out)
    print(f"wrote {out}")


def scalability_figure(plt, ct_tsv, out):
    if not os.path.exists(ct_tsv):
        print(f"scalability: {ct_tsv} not found; skipping.", file=sys.stderr)
        return
    # (suite, kernel) -> {variant: seconds-or-None}
    comp = {}
    for r in _load(ct_tsv):
        s = r.get("compile_s", "").strip()
        val = float(s) if (s and r["status"] == "OK") else None
        comp.setdefault((r["suite"], r["kernel"]), {})[r["variant"]] = val

    families = {}
    for (suite, kernel), v in comp.items():
        sz = _size(kernel)
        if sz is None:
            continue
        families.setdefault(suite, []).append(
            (sz, v.get("biscotti"), v.get("baseline")))
    families = {s: sorted(pts) for s, pts in families.items() if pts}
    if not families:
        print("scalability: no compile-time points; skipping.", file=sys.stderr)
        return

    n = len(families)
    ncol = min(3, n)
    nrow = (n + ncol - 1) // ncol
    fig, axes = plt.subplots(nrow, ncol, figsize=(4 * ncol, 3 * nrow), squeeze=False)
    for ax in axes.flat:
        ax.set_visible(False)
    for i, (suite, pts) in enumerate(sorted(families.items())):
        ax = axes[i // ncol][i % ncol]
        ax.set_visible(True)
        bx = [p[0] for p in pts if p[1] is not None]
        by = [p[1] for p in pts if p[1] is not None]
        cx = [p[0] for p in pts if p[2] is not None]
        cy = [p[2] for p in pts if p[2] is not None]
        if bx:
            ax.plot(bx, by, "o-", label="Biscotti")
        if cx:
            ax.plot(cx, cy, "s--", label="Baseline")
        ax.set_title(suite)
        ax.set_xlabel("problem size")
        ax.set_ylabel("compile time (s)")
        try:
            ax.set_xscale("log"); ax.set_yscale("log")
        except Exception:
            pass
        ax.legend(fontsize="small")
    fig.suptitle("Compile time vs problem size (baselines absent = timed out)")
    fig.tight_layout()
    fig.savefig(out)
    print(f"wrote {out}")


def main():
    res_tsv = sys.argv[1] if len(sys.argv) > 1 else "results/results.tsv"
    base = os.path.dirname(res_tsv) or "."
    ct_tsv = os.path.join(base, "compiletime.tsv")

    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except Exception as e:  # pragma: no cover
        print(f"matplotlib unavailable ({e}); skipping figures. "
              f"`pip install matplotlib` (or `source setup.sh`) to enable them.",
              file=sys.stderr)
        return

    runtime_figure(plt, res_tsv, os.path.join(base, "runtime-speedup.pdf"))
    scalability_figure(plt, ct_tsv, os.path.join(base, "scalability.pdf"))


if __name__ == "__main__":
    main()
