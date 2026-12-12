#!/bin/bash
# cc.sh <src.cpp> <out.obj> [cl flags...]: compile one TU the way the grader does (fx/cc.py), under the lane env and a timeout.
# Exit status is cl's; ` error ` lines are printed. Set C32X_VC71 to choose the compiler root (default: FABLE_VC71 of the lane).
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh; c32_lane
[ $# -ge 2 ] || { sed -n 2,3p "$0"; exit 2; }
python3 -I $C/fx/cc.py "$@"
