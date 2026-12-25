#!/bin/bash
# unittargets.sh ADDRESS LEAF UNIT_ADDRESS...: before an Option S unit is chosen: each unit is compiled at the text of $W, and calltargets.py compares where the unit's copy of LEAF points
# (every call and every table store) with Fable.exe at ADDRESS. Prints the tool's BAD / no binding / summary lines per unit.
A=$1; F=$2; shift 2; cd $W || exit 1
for u in "$@"; do D=$(mktemp -d $L/ut_XXXX); echo $A > $D/rows.txt; printf '%s\t%s\n' $A "$F" > $D/SELF_SYMBOLS.tsv
 python3 - $u $D/$A.obj <<'P'
import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
cc(src(sys.argv[1]),sys.argv[2],flags(sys.argv[1]))
P
 echo "== unit $u"; python3 -I tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/calltargets.py $D $D --exe "$FABLE_EXE" | grep -v '^stand-in' | cut -c1-260; rm -rf "${D:?}"; done
