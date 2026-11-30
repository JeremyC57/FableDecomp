#!/usr/bin/env bash
# q1_509.sh: NF510 serial heavy jobs for O1: r449d strict pair, then the HEAD link-set objects (erase 0x00B7C120, resize 0x00B7EDF0).
: ${S:?}; W=$S/w22/agentNF526; cd $W
bash tools/strictpair485.sh O1 > work/strict_O1.out 2>&1
bash tools/headobj509.sh O1L 00b7c120 00b7edf0 > work/headobj_O1L.out 2>&1
echo done > work/q1_509.done
