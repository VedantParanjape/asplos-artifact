#!/usr/bin/env python3
"""Schedule-quality / speedup table (the paper's Table 1, "Modified Coyote").

Reads results/results.tsv and the sibling results/compiletime.tsv (both written
by run-evaluation.sh) and emits results/ops.csv with, per benchmark, the compile
time, HE-op counts (ct-ct muls, add+sub, rotations) and runtime of the Biscotti
config and of the fully-inlined Baseline, plus the compile-time and runtime
speedups of Biscotti over the Baseline:

    sp_ct = compile(baseline) / compile(biscotti)
    sp_rt = runtime(baseline) / runtime(biscotti)

Column names mirror the paper's data/ops.csv (b_* = Biscotti, c_* = Baseline) so
the output can feed the same table/plot tooling. A baseline that timed out is
reported as "timeout" rather than a number, matching the paper's cross marks.

Usage: table-speedup.py [results/results.tsv]
"""
import csv, os, sys

def load(path, delim="\t"):
    with open(path) as f:
        return list(csv.DictReader(f, delimiter=delim))

def main():
    src = sys.argv[1] if len(sys.argv) > 1 else "results/results.tsv"
    base = os.path.dirname(src) or "."
    out = os.path.join(base, "ops.csv")
    ct_src = os.path.join(base, "compiletime.tsv")

    comp = {}  # (suite,kernel,variant) -> (status, seconds)
    if os.path.exists(ct_src):
        for r in load(ct_src):
            s = r.get("compile_s", "").strip()
            comp[(r["suite"], r["kernel"], r["variant"])] = (
                r["status"], float(s) if s else None)

    runs = {}  # (suite,kernel) -> {variant: row}
    for r in load(src):
        runs.setdefault((r["suite"], r["kernel"]), {})[r["variant"]] = r

    def num(x):
        x = (x or "").strip()
        try: return float(x)
        except ValueError: return None

    def side(v):  # -> (comp_s, mul, addsub, rot, run_ms, status)
        if v is None:
            return ("", "", "", "", "", "MISSING")
        st = v["status"]
        if st != "OK":
            return ("", "", "", "", "", st)
        mul = num(v.get("muls")); add = num(v.get("adds")); sub = num(v.get("subs"))
        rot = num(v.get("rots")); rt = num(v.get("mean_ms"))
        addsub = (add or 0) + (sub or 0) if (add is not None or sub is not None) else None
        key = (v["suite"], v["kernel"], v["variant"])
        cs = comp.get(key, ("", None))[1]
        return (f"{cs:.1f}" if cs is not None else "",
                "" if mul is None else f"{mul:g}",
                "" if addsub is None else f"{addsub:g}",
                "" if rot is None else f"{rot:g}",
                f"{rt:.1f}" if rt is not None else "",
                "OK")

    def sp(base_val, bis_val, base_status):
        if bis_val in (None, "") :
            return ""
        if base_val in (None, ""):
            return "timeout" if base_status == "TIMEOUT" else base_status.lower()
        try:
            return f"{float(base_val)/float(bis_val):.1f}"
        except (ValueError, ZeroDivisionError):
            return ""

    rows = []
    for (suite, kernel), v in sorted(runs.items()):
        bis_row = v.get("biscotti")
        # Scalability-sweep kernels are compile-only (no runtime); they belong in
        # the scalability/compile-time table, not Table 1. Skip them here.
        if bis_row and bis_row.get("status") == "COMPILE_ONLY":
            continue
        b = side(v.get("biscotti"))
        c = side(v.get("baseline"))
        b_ct, b_mul, b_add, b_rot, b_rt, _ = b
        c_ct, c_mul, c_add, c_rot, c_rt, c_st = c
        rows.append([
            f"{suite}_{kernel}",
            b_ct, b_mul, b_add, b_rot, b_rt,
            c_ct, c_mul, c_add, c_rot, c_rt,
            sp(c_ct, b_ct, c_st), sp(c_rt, b_rt, c_st),
        ])

    header = ["benchmark",
              "b_ct", "b_mul", "b_add", "b_rot", "b_rt",
              "c_ct", "c_mul", "c_add", "c_rot", "c_rt",
              "sp_ct", "sp_rt"]
    with open(out, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(header)
        w.writerows(rows)
    print(f"wrote {out}  ({len(rows)} benchmarks)")
    print("note: Table 2 (stock-Coyote ablation) also needs the recursive+stock "
          "config; run-evaluation records the inlined-stock baseline as "
          "'baseline-stock' in results.tsv.")

if __name__ == "__main__":
    main()
