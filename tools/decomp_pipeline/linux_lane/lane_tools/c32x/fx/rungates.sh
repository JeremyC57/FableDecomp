#!/bin/bash
# rungates.sh <run...>: tools/gates.py on each run's NEW strict objects (workdir $A/work/g_<run>: payload, oracle, grade log, lvw), then the
# tracker dry run (tools/trksim2.sh) with the run's rows replaced in place, applying the run's own TABLE_CHANGES / CATALOG_CHANGES /
# DESCRIPTIVE_CHANGES / SELF_SYMBOLS when present. Out: runs/<run>/evidence/GATES.tsv and TRACKER_SIM.tsv (the run's own increment
# against $A/trk/rec.json; rebuild that with tools/headrec.sh after each worktree refresh).
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh; c32_lane
[ $# -ge 1 ] || { sed -n 2,6p "$0"; exit 2; }
for r in "$@"; do R=$A/runs/$r; K=$A/work/g_$r; rm -rf $K; mkdir -p $K
  ln -s $A/x/rw_$r/new/payload.json $K/payload.json; ln -s $A/work/$r/oracle.tsv $K/oracle.tsv; ln -s $R/evidence/GRADE_new_st.txt $K/grade.log; ln -s $A/x/rw_$r/lvw_new_st $K/lvw
  (cd $W && python3 $C/tools/gates.py $K > $K/gates.out 2>&1); cp $K/gates.tsv $R/evidence/GATES.tsv
  if [ -s $R/head/paths.tsv ]; then (eval "$(python3 $C/fx/simargs.py $r $r)"; bash $C/tools/trksim2.sh - $R/evidence/TRACKER_SIM.tsv) > $K/trk.out 2>&1
  else bash $C/fx/groupsim.sh $r $R/evidence/TRACKER_SIM.tsv $r > $K/trk.out 2>&1; fi
  echo "== $r"; cut -f1-12 $R/evidence/GATES.tsv | cut -c1-260; cut -c1-200 $R/evidence/TRACKER_SIM.tsv
done
