#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; P=$(dirname $(readlink -f $0)); cd $S/wt_p4b22
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b22; LT=tools/decomp_pipeline/linux_lane/lane_tools
for a in "$@"; do f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp)
 FL=$(python3 -c "
import sys;sys.path.insert(0,'$LT/naming_batch');import census_pairs as CP;e=CP.catalog('.')
print(' '.join(x for x in e['$a'].get('CompilerFlags','').split() if x not in ('/O2','/Oy','/W3')))")
 python3 $LT/c32x/fx/cc.py $f $P/h_$a.obj $FL >/dev/null
 python3 $LT/c32x/fx/cc.py $P/$a.body.cpp $P/n_$a.obj $FL > $P/n_$a.log 2>&1 || true; grep -v "^rc=0" $P/n_$a.log | head -3
 LTC=$PWD/$LT/coordinator python3 $S/p4b/r22/syms.py $P/h_$a.obj $P/n_$a.obj | cut -c1-170
done
