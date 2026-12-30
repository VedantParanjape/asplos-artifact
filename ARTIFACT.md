# Biscotti Artifact

This is the artifact for **Biscotti: An Approach to Parallel Scheduling for
Vectorized Encrypted Arithmetic Circuits** — a recursive, divide-and-conquer
vectorizing compiler for fully homomorphic encryption (FHE), built on HEIR/MLIR
and targeting the OpenFHE BFV backend.

## Contents

1. [Introduction](#introduction)
2. [Requirements](#requirements)
3. [Using the artifact](#using-the-artifact)
4. [Reproducing the evaluation](#reproducing-the-evaluation)
5. [Demo](#demo)
6. [Usage](#usage)

## Introduction

This Docker image contains everything needed to reproduce the results of the
paper. It includes:

- A snapshot of the **HEIR** compiler (its original June base) with the Biscotti
  recursive-call vectorization pass and its supporting changes applied on top,
  bundled with the image as `heir-biscotti-src.zip`.
- The **Coyote** leaf vectorizer in two checkouts: the modified ("biscotti")
  Coyote that every Biscotti configuration uses, and the unmodified upstream
  ("vanilla") Coyote used only by the ablation that isolates our §5.3
  extensions.
- The **biscotti-bench** benchmark suite: five kernel families — `argmax`,
  `conv`, `det`, `dot`, and `mm` (matrix multiply) — plus the scripts that
  compile, run, and measure them.
- Driver scripts that automate compiling, running, and collecting data, and that
  regenerate the paper's tables and figure.

Biscotti compiles an authored MLIR kernel to an OpenFHE C++ kernel through three
configurations, which the evaluation compares:

- **hoisted** — the full Biscotti pipeline: recursive decomposition plus
  Coyote leaf vectorization. This is the system the paper proposes.
- **biscotti-baseline** — the same program fully unrolled into a single kernel
  (`--baseline`, no decomposition) and scheduled with our modified Coyote. This
  is the whole-program baseline Biscotti falls back to when it does not
  decompose.
- **vanilla-baseline** — like biscotti-baseline, but scheduled with the
  unmodified upstream Coyote (`--baseline-vanilla`). Comparing it against
  biscotti-baseline isolates the effect of our §5.3 Coyote extensions.

## Requirements

### Software

A native **linux/amd64** host. The image builds HEIR and OpenFHE from source via
Bazel; all toolchains are fetched by Bazel, so only Docker is required on the
host.

### Hardware

A multi-core amd64 server. The small and medium kernels run comfortably on a
desktop, but the **large** kernels and the **monolithic baselines** need a
machine with a high core count (the paper used a server with 64+ hardware
threads). On a laptop the monolithic baselines of the larger kernels will not
finish — which is itself one of the paper's points.

## Using the artifact

Build and start the container from the directory containing the `Dockerfile`:

```
docker buildx build --platform linux/amd64 -t biscotti-artifact .
docker run --platform linux/amd64 -it biscotti-artifact bash
```

or, equivalently, with the provided compose file:

```
docker compose build
docker compose run --rm biscotti
```

The image pre-builds the HEIR tools (`heir-opt`, `heir-translate`, `heir-lsp`,
on `PATH`) and both Coyote venvs. OpenFHE is compiled by Bazel the first time a
benchmark binary is built (during the first evaluation run).

### Running the evaluation

Everything below is run **inside the container**, from the repo root
(`/home/builder/heir`). Source the environment once per shell first:

```
source setup.sh
```

This sets `COYOTE_BISCOTTI_DIR` / `COYOTE_VANILLA_DIR` (so the vectorizer can
find each Coyote checkout) and activates the small matplotlib venv used for the
figure.

## Reproducing the evaluation

```
source setup.sh
./run-evaluation.sh small
```

For each kernel in the preset this compiles all three configurations (with a
3600s per-compile cap, as in the paper), runs each one pinned with a fixed
OpenMP thread count (20 repetitions, for a tight 95% confidence interval), and
writes results under `results/`:

- `results/ops.csv` — reproduces the paper's **Table 1 (Modified Coyote
  Vectorizer)**: per benchmark, the compile time (`b_ct`), ct-ct multiplies
  (`b_mul`), adds+subs (`b_add`), rotations (`b_rot`) and runtime (`b_rt`) of
  **Biscotti**, the same columns for the fully-inlined **Baseline** (`c_*`), and
  the compile-time / runtime speedups (`sp_ct`, `sp_rt`). A baseline that hit
  the 3600s timeout shows as `timeout`, matching the paper's cross (✗).
- `results/compiletime.csv` — the compile time of each configuration per
  benchmark, the data behind the **scalability figure** (`fig:scalability`):
  Biscotti's compile time grows gently with program size while the fully-inlined
  baseline grows steeply and stops completing at the largest sizes.
- `results/runtime-speedup.pdf` — the per-benchmark runtime figure
  (`fig:runtime`).
- `results/scalability.pdf` — the compile-time-vs-problem-size figure per family
  (`fig:scalability`), drawn from the `all` preset's full size sweep.
- `results/results.tsv`, `results/compiletime.tsv` — the raw measurements, plus
  per-benchmark logs under `results/logs/` and `results/json/`.

The Table-1 / runtime set is exactly the paper's RQ1 sizes (Section 6): `mm`
(4×4, 6×6 tiled 2×2 and 3×3, 8×8, 16×16), `conv` (4×4, 6×6, 10×10 with a 3×3
filter), `dot` (48, 96, 192), `det` (3×3, 4×4, 5×5; built at inlining threshold
8 rather than the default 100, per the paper), and `argmax` (7, 8, 9). These are
compiled and run in all three configurations. The preset tiers (editable at the
top of `run-evaluation.sh`) control how much runs:

1. `small` — the smallest kernel of each family; finishes quickly.
2. `medium` — the middle sizes.
3. `large` — the largest Table-1 sizes; here the fully-inlined baselines run to
   the 3600s timeout and are reported as `timeout`, the paper's crosses.
4. `all` — the full Table-1 set **plus the scalability sweep** (the extra sizes
   the RQ2 figure plots: `conv` to 130, `dot` to 3072, `argmax` to 256, and
   `mm32x32`). The sweep is **compiled only** — its compile time feeds
   `fig:scalability`, it is not run, which also avoids regenerating the few
   kernels that needed manual edits to their emitted C++. `all` is long: the
   fully-inlined baselines on the biggest sweep sizes run to the timeout.

**Ablation (Table 2, Stock Coyote Vectorizer).** The §5.3 Coyote extensions are
isolated by comparing against the *stock* Coyote backend. `run-evaluation.sh`
builds the fully-inlined stock-Coyote baseline (the `baseline-stock` rows in
`results.tsv`, from `build.sh --baseline-vanilla`). Fully reproducing Table 2
additionally needs the *decomposed* program scheduled with stock Coyote, which
`build.sh` does not expose as a single flag; run it by pointing the scheduler at
the vanilla checkout (`COYOTE_PYTHON_PATH=$COYOTE_VANILLA_DIR`) for a default
(decomposed) build.

**Granularity (Table 3 / RQ3).** The coarser-vs-finer `mm_6x6` tiling (2×2 vs
3×3) is already covered by the `mm` entries above. The inlining-threshold sweep
on `det_4x4` is reproduced by compiling it at several thresholds and comparing
the reported compile time and rotation count:

```
./biscotti-bench/scripts/build.sh --threshold=80  det det_4
./biscotti-bench/scripts/build.sh --threshold=84  det det_4
./biscotti-bench/scripts/build.sh --threshold=375 det det_4
./biscotti-bench/scripts/build.sh --threshold=400 det det_4
```

To copy the results out to the host:

```
docker cp $(docker ps -q):/home/builder/heir/results .
```

### Recompiling the HEIR tools

The image already builds them, but to rebuild:

```
bazel build -c opt //tools:heir-opt //tools:heir-translate //tools:heir-lsp
```

Always build with `-c opt` (release / NDEBUG); debug builds give meaningless
compile-time numbers.

### Scripts

- `run-evaluation.sh <small|medium|large|all>` — the top-level driver described
  above.
- `biscotti-bench/scripts/build.sh [--baseline|--baseline-vanilla|--threshold=N] <suite> <kernel>`
  — compile one MLIR kernel through HEIR to an OpenFHE C++ triple
  (`kernel.cpp` + `kernel.h` + `benchmark.cpp`) under
  `biscotti-bench/benchmarks/<suite>/output/`, recording compile timing and
  HE-op counts.
- `biscotti-bench/scripts/run.sh [--compare|--baseline|--baseline-vanilla] <suite> <kernel> [-- <benchmark args>]`
  — build and run one benchmark; `--compare` runs all three configurations
  back-to-back and diffs them pairwise.
- `biscotti-bench/scripts/prep.sh` — registers the `_baseline_vanilla` benchmark
  targets (run once; `run-evaluation.sh` does this automatically).
- `table-speedup.py`, `table-compiletime.py`, `plot-speedup.py` — turn the raw
  `results/*.tsv` into the CSVs and figure.

## Demo

### A single kernel, all three configurations

Compile and run `mm4x4` in all three configurations and diff them:

```
source setup.sh
./biscotti-bench/scripts/build.sh                  mm mm4x4   # hoisted
./biscotti-bench/scripts/build.sh --baseline       mm mm4x4   # biscotti-baseline
./biscotti-bench/scripts/build.sh --baseline-vanilla mm mm4x4 # vanilla-baseline
./biscotti-bench/scripts/run.sh --compare          mm mm4x4 -- --benchmark_repetitions=5
```

`build.sh` prints the HE-op counts for each config (`ct_ct_muls`, `adds`,
`subs`, `rotations`); the hoisted `mm4x4` schedules to a single rotation.

## Usage

### Writing a Biscotti kernel

Kernels are authored as MLIR under `biscotti-bench/benchmarks/<suite>/src/`. The
simplest way to start a new one is to copy an existing kernel of the same family
as a template and edit it:

```
cd biscotti-bench/benchmarks/mm/src
cp mm4x4.mlir mm5x5.mlir     # then edit the dimensions / recursive structure
```

Register the new `(kernel, size)` tuple in the suite's `BUILD` file (follow the
list-comprehension pattern already there, which emits one benchmark binary per
kernel and variant), then compile and run it:

```
cd /home/builder/heir
source setup.sh
./biscotti-bench/scripts/build.sh mm mm5x5
./biscotti-bench/scripts/run.sh   mm mm5x5 -- --benchmark_repetitions=5
```

### Invoking the compiler directly

`build.sh` runs the following HEIR pipeline; you can run the stages by hand to
inspect the intermediate MLIR. All paths must be absolute, and the Coyote
scheduler must be reachable (`source setup.sh` first, which exports
`COYOTE_BISCOTTI_DIR`; the pass reads `COYOTE_PYTHON_PATH`).

Step 0 — recursive-call vectorization (this is where Coyote runs):

```
heir-opt <input.mlir> \
  --recursive-call-vectorization=node-size-threshold=100 \
  --canonicalize --cse --symbol-dce \
  -o <recursed.mlir>
python3 biscotti-bench/scripts/strip_scaffold.py <recursed.mlir> -o <recursed.mlir>
```

`--threshold=-1` (equivalently `build.sh --baseline`) fully unrolls the
recursive calls into a single kernel — the whole-program baseline.

Step 1 — lower to BFV and then to the OpenFHE scheme (`<N>` is the
ciphertext degree; `build.sh` auto-detects it from the recursed MLIR):

```
heir-opt <recursed.mlir> \
  --mlir-to-bfv="enable-arithmetization=false ciphertext-degree=<N> plaintext-modulus=65537 enable-split-preprocessing=1" \
  --scheme-to-openfhe \
  -o <openfhe.mlir>
```

Steps 2–4 — emit the OpenFHE C++ kernel, its header, and the benchmark harness:

```
heir-translate <openfhe.mlir> --openfhe-include-type=source-relative --emit-openfhe-pke        -o kernel.cpp
heir-translate <openfhe.mlir> --openfhe-include-type=source-relative --emit-openfhe-pke-header -o kernel.h
heir-translate <openfhe.mlir> --emit-openfhe-pke-harness --harness-header-include="kernel.h"   -o benchmark.cpp
```

The emitted triple is what the `//biscotti-bench/benchmarks/<suite>:bench_<kernel>`
Bazel target compiles and links against OpenFHE and google-benchmark.
