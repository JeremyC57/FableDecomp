#!/bin/bash
# groupsim.sh <tag> <out.tsv> <run>...: one tracker dry run for runs that land together (in-place and new-row runs mixed): fx/simargs.py
# gives the options; the new rows of each new-row run (work/run_<run>/payload.json + pairs/) are added through one merged workdir.
# Out: <out.tsv> = the group's own increment against $A/trk/rec.json. Copy it into each run's evidence/TRACKER_SIM.tsv when they land as one group.
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh
[ $# -ge 3 ] || { sed -n 2,5p "$0"; exit 2; }
tag=$1; out=$2; shift 2; eval "$(python3 $C/fx/simargs.py $tag "$@")"
M=$A/work/sim_$tag/new; rm -rf $M; mkdir -p $M/pairs; addrs=""
python3 - $M "$@" <<'PY'
import json, sys, os, glob, shutil
M = sys.argv[1]; A = os.environ["A"]; ent = []
for r in sys.argv[2:]:
    K = f"{A}/work/run_{r}"
    if not os.path.exists(f"{K}/payload.json") or os.path.exists(f"{A}/runs/{r}/head/paths.tsv"): continue
    ent += json.load(open(f"{K}/payload.json"))["result"]["authored"]
    for p in glob.glob(f"{K}/pairs/*.tsv"): shutil.copy(p, f"{M}/pairs/")
json.dump({"result": {"authored": ent}}, open(f"{M}/payload.json", "w")); open(f"{M}/addrs", "w").write(" ".join(e["address"] for e in ent))
PY
addrs=$(cat $M/addrs); bash $C/tools/trksim2.sh $( [ -n "$addrs" ] && echo $M || echo - ) $out $addrs
