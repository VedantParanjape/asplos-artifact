#!/usr/bin/env python3
"""Generate ciphertext-level glue (mode-B seam repack) between two
Biscotti-emitted OpenFHE kernels, by parsing the slot layouts straight out of
their emitted kernel.cpp encode/decode functions.

A kernel's encode function  (<prefix>__encrypt__argN)  tells us, for input argN,
which logical tensor index sits in each packed slot.  Its decode function
(<prefix>__decrypt__resultM)  tells us which slot each logical output index is
read from.  Given a producer kernel and a consumer kernel, we emit, for every
consumer input arg, a rotate+mask+add program that gathers the producer's
outputs into the consumer's expected layout.  Rotations are keyed by distinct
slot displacement, shared across args, so the reported count is the real
rotation-key cost of the seam.

Usage:
  gen_glue.py <producer_kernel.cpp> <producer_prefix> \
              <consumer_kernel.cpp> <consumer_prefix> [--N 4096] [--emit out.h]
"""
import re, sys, argparse

def parse_kernel(path, prefix):
    txt = open(path).read()
    def body(fn):
        m = re.search(r'\b'+re.escape(fn)+r'\s*\([^)]*\)\s*\{', txt)
        if not m: return None
        i = m.end(); depth = 1
        while i < len(txt) and depth:
            if txt[i]=='{': depth+=1
            elif txt[i]=='}': depth-=1
            i+=1
        return txt[m.end():i]

    inputs = {}   # argN -> list of (slot, logical_index)   (zero slots omitted)
    n = 0
    while True:
        b = body(f'{prefix}__encrypt__arg{n}')
        if b is None: break
        var2log = {}
        for vm in re.finditer(r'int32_t (v\d+)\s*=\s*v0\[(\d+)\]', b):
            var2log[vm.group(1)] = int(vm.group(2))
        # the packed layout vector (longest {..} list of vN tokens)
        best = max(re.findall(r'\{([^{}]*v\d+[^{}]*)\}', b), key=len)
        toks = [t.strip() for t in best.split(',')]
        layout = []
        for slot, tok in enumerate(toks):
            if tok in var2log:
                layout.append((slot, var2log[tok]))
        inputs[n] = layout
        n += 1

    outputs = {}  # resultM -> list of (logical_index, slot)
    m = 0
    while True:
        b = body(f'{prefix}__decrypt__result{m}')
        if b is None: break
        # var -> slot from the v18[slot + 256*..] reads
        var2slot = {vm.group(1): int(vm.group(2))
                    for vm in re.finditer(r'(v\d+)\s*=\s*v\d+\[(\d+)\s*\+\s*\d+\s*\*', b)}
        # the returned result vector gives logical order; a zero const (vN not a
        # read) means that logical index lives in another result ciphertext.
        rv = re.search(r'std::vector<int32_t>\s+(v\d+)\s*=\s*\{([^}]*)\}\s*;\s*return\s+\1', b)
        out = []
        if rv:
            for logical, tok in enumerate(t.strip() for t in rv.group(2).split(',')):
                if tok in var2slot:
                    out.append((logical, var2slot[tok]))
        else:  # fallback: reads in order
            out = [(k, s) for k, s in enumerate(var2slot.values())]
        outputs[m] = out
        m += 1
    return inputs, outputs

def build_glue(prod_outputs, cons_input, N):
    """prod_outputs: {resultM:[(logical,slot)]}; cons_input:[(slot,logical)].
    Returns dict (src_result, rot) -> [target slots], and the logical->(res,slot) map."""
    log2src = {}
    for res, lst in prod_outputs.items():
        for log, slot in lst:
            log2src[log] = (res, slot)
    glue = {}
    for p, log in cons_input:
        res, src = log2src[log]
        rot = (src - p) % N          # EvalRotate(ct,rot): new[p]=old[src]
        glue.setdefault((res, rot), []).append(p)
    return glue

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('prod'); ap.add_argument('prod_prefix')
    ap.add_argument('cons'); ap.add_argument('cons_prefix')
    ap.add_argument('--N', type=int, default=4096)
    ap.add_argument('--emit')
    ap.add_argument('--cons-args', default=None, help='comma list of consumer arg indices to glue')
    a = ap.parse_args()
    _, pout = parse_kernel(a.prod, a.prod_prefix)
    cin, _  = parse_kernel(a.cons, a.cons_prefix)
    print(f"producer outputs: {[(r,len(v)) for r,v in pout.items()]}")
    print(f"consumer inputs : {[(i,len(v)) for i,v in cin.items()]}")
    all_rots = set()
    per_arg = {}
    sel = set(int(x) for x in a.cons_args.split(',')) if a.cons_args else set(cin)
    for arg, layout in cin.items():
        if arg not in sel: continue
        glue = build_glue(pout, cin[arg], a.N)
        per_arg[arg] = glue
        for (res, rot) in glue: all_rots.add(rot)
    nonzero = sorted(r for r in all_rots if r != 0)
    print(f"distinct rotations (incl 0): {len(all_rots)}  rotation keys (nonzero): {len(nonzero)}")
    if a.emit:
        with open(a.emit,'w') as f:
            f.write("#pragma once\n#include <vector>\n#include <tuple>\n")
            f.write("static const std::vector<int> GLUE_ROTS = {"+",".join(map(str,nonzero))+"};\n")
            for arg, glue in per_arg.items():
                f.write(f"// consumer arg{arg}: (src_result, rot, [slots])\n")
                f.write(f"static const std::vector<std::tuple<int,int,std::vector<int>>> GLUE_ARG{arg} = {{\n")
                for (res,rot),slots in sorted(glue.items()):
                    f.write(f"  {{{res},{rot},{{{','.join(map(str,slots))}}}}},\n")
                f.write("};\n")
        print("wrote", a.emit)

if __name__ == '__main__':
    main()
