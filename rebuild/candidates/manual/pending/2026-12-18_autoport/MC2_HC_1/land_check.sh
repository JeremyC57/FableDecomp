#!/bin/bash
exec bash "$(git -C "$(dirname "$0")" rev-parse --show-toplevel)/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh" "$(cd "$(dirname "$0")" && pwd)" "$@"   # the shared kit gate (tools02 G1); it writes its own ghidra_out/labels file
