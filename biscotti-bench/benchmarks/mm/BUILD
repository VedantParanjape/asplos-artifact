load("@rules_cc//cc:cc_binary.bzl", "cc_binary")
load("@rules_cc//cc:cc_library.bzl", "cc_library")

package(
    default_applicable_licenses = ["@heir//:license"],
    default_visibility = ["//visibility:public"],
)

# Suite-level shared code: workload hooks (bench_hooks::*) and reference
# implementation (reference_matmul + gen_random_matrix). Every mm bench
# binary depends on this.
cc_library(
    name = "hooks",
    hdrs = [
        "bench_hooks.h",
        "reference.h",
    ],
    # Dependents get this dir on their include path so the emitted
    # benchmark.cpp can `#include "bench_hooks.h"` and reference.h can
    # `#include "types.h"` (via common:types's own includes).
    includes = ["."],
    deps = [
        "//biscotti-bench/benchmarks/common:types",
    ],
)

# One cc_binary per (kernel, size, variant). Variants:
#   ""          — hoisted / coyote-optimized (default from build.sh)
#   "_baseline" — biscotti inline=-1, fully unrolled (build.sh --baseline)
# The three source files (kernel.{cpp,h}, benchmark.cpp) live in
# output/<kernel><variant>/, produced by scripts/build.sh.
#
# Add a new (kernel, size) tuple below to register both variants of a
# new benchmark.
[
    cc_binary(
        name = "bench_" + kernel + variant,
        srcs = [
            "output/" + kernel + variant + "/benchmark.cpp",
            "output/" + kernel + variant + "/kernel.cpp",
            "output/" + kernel + variant + "/kernel.h",
        ],
        copts = [
            "-DBENCH_HOOKS_SIZE=" + size,
            # HEIR PKE emitter currently emits `std::vector<size_t> = {-1, 1}`
            # for rotation shifts; the narrowing is well-defined and the
            # runtime does mod-ring reduction, so silence the warning until
            # the emitter is fixed upstream.
            "-Wno-c++11-narrowing",
        ],
        # Put the per-kernel output dir on the include path so the
        # emitted benchmark.cpp can `#include "kernel.h"` bare.
        includes = ["output/" + kernel + variant],
        deps = [
            ":hooks",
            "//biscotti-bench/benchmarks/common:types",
            "@google_benchmark//:benchmark_main",
            "@openfhe//:core",
            "@openfhe//:pke",
        ],
    )
    for kernel, size in [
        ("mm4x4", "4"),
        ("mm6x6_3x3", "6"),
        ("mm6x6_2x2", "6"),
        ("mm8x8", "8"),
    ]
    for variant in [
        "",
        "_baseline",
        "_baseline_vanilla",
    ]
]

# mm16x16: hoisted-only (baseline / baseline_vanilla were never emitted, so it
# can't join the comprehension above without demanding missing srcs). Emits
# M = 3 ciphertext results reconstructed by summing disjoint layout fragments.
cc_binary(
    name = "bench_mm16x16",
    srcs = [
        "output/mm16x16/benchmark.cpp",
        "output/mm16x16/kernel.cpp",
        "output/mm16x16/kernel.h",
    ],
    copts = [
        "-DBENCH_HOOKS_SIZE=16",
        "-Wno-c++11-narrowing",
    ],
    includes = ["output/mm16x16"],
    deps = [
        ":hooks",
        "//biscotti-bench/benchmarks/common:types",
        "@google_benchmark//:benchmark_main",
        "@openfhe//:core",
        "@openfhe//:pke",
    ],
)

# mm32x32: hoisted-only, 2x the side of mm16x16. Generated from the same
# recursive @mm (only @main's sizes differ). Stress test for the lane_placement
# greedy seed on the larger 2048->1024 last-level reduction.
cc_binary(
    name = "bench_mm32x32",
    srcs = [
        "output/mm32x32/benchmark.cpp",
        "output/mm32x32/kernel.cpp",
        "output/mm32x32/kernel.h",
    ],
    copts = [
        "-DBENCH_HOOKS_SIZE=32",
        "-Wno-c++11-narrowing",
    ],
    includes = ["output/mm32x32"],
    deps = [
        ":hooks",
        "//biscotti-bench/benchmarks/common:types",
        "@google_benchmark//:benchmark_main",
        "@openfhe//:core",
        "@openfhe//:pke",
    ],
)

# Hand-rolled (A*B)*C composition driver: chains two mm4x4 invocations under
# one shared context. Not a google_benchmark; a plain main() that prints
# PASS/FAIL for the single-kernel, oracle-seam, and direct-feed-seam stages.
cc_binary(
    name = "compose_mm4x4",
    srcs = [
        "output/mm4x4/compose_mm.cpp",
        "output/mm4x4/kernel.cpp",
        "output/mm4x4/kernel.h",
        "output/mm4x4/seam_tables.h",
    ],
    copts = [
        "-DBENCH_HOOKS_SIZE=4",
        "-Wno-c++11-narrowing",
    ],
    includes = ["output/mm4x4"],
    deps = [
        ":hooks",
        "//biscotti-bench/benchmarks/common:types",
        "@openfhe//:core",
        "@openfhe//:pke",
    ],
)

# Monolithic MLP baseline verifier: confirms the single-schedule
# mm->square->mm kernel decrypts to the plaintext reference, and times it.
cc_binary(
    name = "verify_mlp4x4_baseline",
    srcs = [
        "output/mlp4x4_baseline/verify_mlp.cpp",
        "output/mlp4x4_baseline/kernel.cpp",
        "output/mlp4x4_baseline/kernel.h",
    ],
    copts = [
        "-DBENCH_HOOKS_SIZE=4",
        "-Wno-c++11-narrowing",
    ],
    includes = ["output/mlp4x4_baseline"],
    deps = [
        ":hooks",
        "//biscotti-bench/benchmarks/common:types",
        "@openfhe//:core",
        "@openfhe//:pke",
    ],
)
