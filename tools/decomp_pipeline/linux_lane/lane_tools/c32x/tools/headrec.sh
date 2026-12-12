#!/bin/bash
# headrec.sh [out.json]: rebuild the tracker baseline from the worktree as it is: naming_status.py --dump-rec into $A/trk/rec.json
# (default). Rebuild it after every worktree refresh, before measuring a run's own tracker increment (tools/trksim2.sh compares to it).
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh
OUT=${1:-$A/trk/rec.json}; mkdir -p $(dirname $OUT)
cd $W && FABLE_ROOT=$W python3 tools/decomp_pipeline/naming_status.py --out $A/trk/out --dump-rec $OUT > $A/trk/headrec.log 2>&1 || { echo "naming_status failed, see $A/trk/headrec.log"; exit 1; }
python3 -c "import json,collections,sys; r=json.load(open(sys.argv[1])); print(len(r),'addresses', dict(collections.Counter(v.get('status') for v in r.values()).most_common(8)))" $OUT
