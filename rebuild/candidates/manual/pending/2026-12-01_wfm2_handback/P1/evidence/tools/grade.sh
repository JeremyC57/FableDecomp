#!/usr/bin/env bash
# grade.sh <addr>... : stock vland, non-strict then strict, sequential. Logs in work/pay/<addr>/{ns,st}.log ; summary appended to work/GRADES_LOG.tsv
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
P=$S/w22/wfm2/P1; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
cd /home/user/FableDecomp
for a in "$@"; do
  python3 -I $P/work/tools/mk.py $a >/dev/null || { echo "$a MKFAIL"; continue; }
  D=$P/work/pay/$a
  for mode in ns st; do
    if [ -e $S/LANDING_IN_PROGRESS ]; then echo "$a $mode LANDING_IN_PROGRESS - not graded" | tee -a $P/work/GRADES_LOG.tsv; continue; fi
    if [ $mode = st ]; then X="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_STRICT_RELOCS=1"; else X=""; fi
    env $X LANDVERIFY_WORK=$D/wd_$mode timeout 900 python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py $D/payload.json $D/oracle.tsv > $D/$mode.log 2>&1 < /dev/null; rc=$?
    if [ -e $S/LANDING_IN_PROGRESS ]; then note="LANDING_STARTED_DURING(void)"; else note=""; fi
    line=$(grep -E "^$a +[A-Z_]+" $D/$mode.log | grep -v " WARN " | tail -1 | tr -s ' ' | cut -c1-200)
    printf '%s\t%s\trc=%s\t%s\t%s\t%s\n' "$a" "$mode" "$rc" "$line" "$(sha1sum < $P/rows/$a.cpp | cut -c1-10)" "$note" | tee -a $P/work/GRADES_LOG.tsv
  done
done
echo ALLDONE
