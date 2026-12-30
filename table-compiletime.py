#!/usr/bin/env python3
"""Compile-time table.

Reads results/compiletime.tsv (written by run-evaluation.sh) and emits
results/compiletime.csv with, per kernel, the HEIR compile time of each config
and the compile-time speedup of the hoisted (decomposed) compile over each
baseline that finished:

    compile_speedup_vs_biscotti_baseline = compile_s(biscotti-baseline) / compile_s(hoisted)
    compile_speedup_vs_vanilla_baseline  = compile_s(vanilla-baseline)  / compile_s(hoisted)

A baseline that timed out is reported as TIMEOUT -- the point of the large
kernels is precisely that the monolithic baseline does not finish.

Usage: table-compiletime.py [results/compiletime.tsv]
"""
import csv, os, sys

def main():
    src = sys.argv[1] if len(sys.argv) > 1 else "results/compiletime.tsv"
    out = os.path.join(os.path.dirname(src) or ".", "compiletime.csv")

    rows = {}  # (suite,kernel) -> {variant: (status, seconds)}
    with open(src) as f:
        for r in csv.DictReader(f, delimiter="\t"):
            key = (r["suite"], r["kernel"])
            s = r.get("compile_s", "").strip()
            rows.setdefault(key, {})[r["variant"]] = (
                r["status"], float(s) if s else None)

    def cell(v, name):
        return v.get(name, ("MISSING", None))

    def speedup(base_st, base_s, hoist_s):
        if hoist_s is None:
            return "hoisted-missing"
        if base_s is None:
            return base_st
        return f"{base_s / hoist_s:.2f}x"

    with open(out, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["suite", "kernel",
                    "hoisted_s", "biscotti_baseline_s", "vanilla_baseline_s",
                    "compile_speedup_vs_biscotti_baseline",
                    "compile_speedup_vs_vanilla_baseline"])
        for (suite, kernel), v in sorted(rows.items()):
            h_st, h = cell(v, "biscotti")
            b_st, b = cell(v, "baseline")
            va_st, va = cell(v, "baseline-stock")
            w.writerow([
                suite, kernel,
                f"{h:.3f}" if h is not None else h_st,
                f"{b:.3f}" if b is not None else b_st,
                f"{va:.3f}" if va is not None else va_st,
                speedup(b_st, b, h),
                speedup(va_st, va, h),
            ])
    print(f"wrote {out}")

if __name__ == "__main__":
    main()
