#!/bin/bash
# pk.sh <run>: pk_all (land_check's command line: --tsv --merge-anon --fold-eg, --leaf=<leaf>) on every row's NEW plain object (in the
# run's shadow root $A/x/rw_<run>/sbx, so self_symbols / sources are the run's) and on its HEAD object (worktree).
# Out: runs/<run>/evidence/PKLAND_new_<addr>.tsv and PKLAND_head_<addr>.tsv; prints the verdict counts and the `# leaf` line.
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh; c32_lane
[ $# -eq 1 ] || { sed -n 2,4p "$0"; exit 2; }
R=$A/runs/$1; K=$A/x/rw_$1; P=tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py
tail -n +2 $R/RESULTS.tsv | while IFS=$'\t' read a v old new rest; do
  no=$(c32_obj $K/lvw_new_ns $a); ho=$(c32_obj $K/lvw_head_ns $a)
  [ -n "$no" ] && (cd $K/sbx && FABLE_ROOT=$K/sbx timeout 900 python3 -I -B $P $no $a --leaf=$new --tsv --merge-anon --fold-eg > $R/evidence/PKLAND_new_$a.tsv 2>&1)
  [ -n "$ho" ] && (cd $W && FABLE_ROOT=$W timeout 900 python3 -I -B $P $ho $a --leaf=$old --tsv --merge-anon --fold-eg > $R/evidence/PKLAND_head_$a.tsv 2>&1)
  echo "== $a new:"; grep -v '^#' $R/evidence/PKLAND_new_$a.tsv 2>/dev/null | cut -f1 | sort | uniq -c; grep '^# leaf' $R/evidence/PKLAND_new_$a.tsv 2>/dev/null
done
