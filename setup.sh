#!/bin/bash
# Source this (`source setup.sh`) from the HEIR repo root before running any
# evaluation or build script.
#
# It points the Coyote leaf scheduler at the two in-tree checkouts so that
# biscotti-bench/scripts/build.sh can find each one's bridge script and venv:
#   COYOTE_BISCOTTI_DIR - the modified Coyote (used by every config except the
#                         --baseline-vanilla ablation)
#   COYOTE_VANILLA_DIR  - the unmodified upstream Coyote (used by
#                         --baseline-vanilla only)
# build.sh activates whichever venv it needs itself; this just sets the paths.
#
# It also activates the small matplotlib venv used by the plotting/table scripts
# when that venv exists (it does inside the artifact image).

_SETUP_SRC="${BASH_SOURCE[0]:-$0}"
HEIR_ROOT="$(cd -- "$(dirname -- "${_SETUP_SRC}")" && pwd)"

export COYOTE_BISCOTTI_DIR="${HEIR_ROOT}/lib/Transforms/CoyoteVectorizer/coyote"
export COYOTE_VANILLA_DIR="${HEIR_ROOT}/lib/Transforms/CoyoteVectorizer/coyote-vanilla"

echo "HEIR_ROOT            = ${HEIR_ROOT}"
echo "COYOTE_BISCOTTI_DIR  = ${COYOTE_BISCOTTI_DIR}"
echo "COYOTE_VANILLA_DIR   = ${COYOTE_VANILLA_DIR}"

for _venv in /home/builder/artifact-venv /opt/artifact-venv "${HEIR_ROOT}/artifact-venv"; do
  if [[ -f "${_venv}/bin/activate" ]]; then
    # shellcheck disable=SC1091
    source "${_venv}/bin/activate"
    echo "activated artifact-venv (matplotlib) for plotting/table scripts: ${_venv}"
    break
  fi
done
