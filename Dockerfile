# syntax=docker/dockerfile:1

# Biscotti artifact image.
#
# Builds the Biscotti FHE vectorizing compiler (HEIR + the recursive-call
# vectorization pass) from source and sets up the benchmark suite so the paper's
# evaluation can be reproduced inside the container.
#
# The source tree is bundled alongside this Dockerfile as heir-biscotti-src.zip:
# a snapshot of the HEIR compiler on its original (June) base with the Biscotti
# recursive-call vectorization pass, the OpenFHE-PKE harness emitter, the two
# Coyote leaf-vectorizer checkouts, and the biscotti-bench suite applied on top.
# It is shipped as a zip (no external repository) so the image is self-contained.
#
# Build (amd64):
#   docker buildx build --platform linux/amd64 -t biscotti-artifact .
#   docker run --platform linux/amd64 -it biscotti-artifact bash
# or, with the provided compose file:
#   docker compose build && docker compose run --rm biscotti

FROM --platform=linux/amd64 ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

# Host utilities. Bazel fetches the C/C++, Go, Rust and Python toolchains and
# OpenFHE itself. python3-venv is for the Coyote scheduler venvs; numactl is for
# the pinned, low-variance benchmarking the evaluation scripts do.
RUN apt-get update && apt-get install -y --no-install-recommends \
        git wget curl ca-certificates build-essential \
        python3 python-is-python3 python3-venv python3-pip \
        numactl time unzip zip \
    && rm -rf /var/lib/apt/lists/*

# Bazelisk installed as `bazel`; it reads the repo's .bazelversion and fetches
# that exact Bazel release automatically.
RUN wget -q -O /usr/local/bin/bazel \
        https://github.com/bazelbuild/bazelisk/releases/latest/download/bazelisk-linux-amd64 \
    && chmod +x /usr/local/bin/bazel

# Bazel refuses to run as root; build as a non-root user (uid pinned to 1000 to
# match the cache-mount ownership below).
RUN useradd -m -u 1000 -s /bin/bash builder
USER builder
WORKDIR /home/builder

# Unpack the bundled source snapshot (HEIR with the Biscotti work already
# applied), so there is no external repository dependency and no patch step.
COPY --chown=builder:builder heir-biscotti-src.zip /home/builder/heir-biscotti-src.zip
RUN unzip -q heir-biscotti-src.zip && rm heir-biscotti-src.zip
WORKDIR /home/builder/heir

# Coyote leaf scheduler venvs. The recursive-call-vectorization pass shells out
# to run_coyote_from_circuit.py and expects a .venv (networkx + z3-solver) next
# to it. There are two checkouts: the modified "biscotti" Coyote used by every
# config, and the unmodified upstream "vanilla" Coyote used only by the
# --baseline-vanilla ablation. Build both venvs from their own requirements.txt.
RUN for d in lib/Transforms/CoyoteVectorizer/coyote \
             lib/Transforms/CoyoteVectorizer/coyote-vanilla; do \
        [ -d "$d" ] || continue; \
        python3 -m venv "$d/.venv" \
        && "$d/.venv/bin/pip" install --no-cache-dir -r "$d/requirements.txt"; \
    done

# Build the HEIR tools once, in release mode (-c opt enables NDEBUG and gives
# meaningful compile-time numbers). The Bazel cache lives in a BuildKit cache
# mount so it survives rebuilds and never forces a full LLVM recompile. The mount
# is build-time only, so the finished binaries are copied into the image after.
RUN --mount=type=cache,target=/home/builder/.cache,uid=1000,gid=1000 \
    bazel build -c opt \
        //tools:heir-opt \
        //tools:heir-translate \
        //tools:heir-lsp \
    && mkdir -p /home/builder/bin \
    && find -L bazel-bin -maxdepth 4 -type f \
         \( -name heir-opt -o -name heir-translate -o -name heir-lsp \) \
         -exec cp {} /home/builder/bin/ \;

# Artifact driver scripts, copied into the repo root so they sit beside
# biscotti-bench/ and can drive scripts/build.sh and scripts/run.sh.
COPY --chown=builder:builder setup.sh run-evaluation.sh ./
COPY --chown=builder:builder table-speedup.py table-compiletime.py plot-speedup.py ./
RUN chmod +x setup.sh run-evaluation.sh

# A small venv for the plotting/table scripts (matplotlib).
RUN python3 -m venv /home/builder/artifact-venv \
    && /home/builder/artifact-venv/bin/pip install --no-cache-dir matplotlib

ENV PATH="/home/builder/bin:${PATH}"

# Under qemu-user emulation (Apple-silicon host), LLVM's OpenMP runtime aborts
# while probing CPU affinity (OMP: Error #13 at kmp_affinity.cpp:981 -> SIGABRT),
# which kills heir-opt. Disabling affinity and pinning to one thread sidesteps
# the emulated probe. Harmless on a native amd64 host.
ENV KMP_AFFINITY=disabled
ENV OMP_NUM_THREADS=1

CMD ["/bin/bash"]
