cd /home/user/FableDecomp; export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; export PYTHONDONTWRITEBYTECODE=1
set -u; L=$S/r29/nf565land; CLAIM=NF565; BP=2026-12-01_landing_nf565; BASE=$S/r29/hp34land/post_trk/trk/after.json
D=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; LC=$D/land_check.py; AT=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py
stop() { echo "STOPPED: $1"; exit 1; }
ok() { grep -E "^(OK|NOTE|FAIL)" "$1" | cut -c1-240; grep -q "^STOPPED" "$1" && stop "$2 (see $1)"; return 0; }
for r in F7 S1; do lb=$(echo $r | tr A-Z a-z); timeout 7200 python3 $LC land $L/$r ${BP}_$lb ${CLAIM,,}_$lb --work $L/land_$r > $L/land_$r.log 2>&1; echo "== land $r"; ok $L/land_$r.log "land $r"; done
for r in L1 F7 S1; do f=$L/$r/HAND_TABLE_CHANGES.tsv; [ -f $f ] && [ $(tail -n +2 $f | grep -c .) -gt 0 ] || continue
  python3 $AT $f --dry > $L/hand_$r.log 2>&1 || stop "HAND --dry $r"; python3 $AT $f >> $L/hand_$r.log 2>&1 || stop "HAND $r"; echo "== hand $r: $(head -1 $L/hand_$r.log)"; done
timeout 2400 python3 $LC post $L/L1 ${BP}_l1 --work $L/post_trk --base $BASE --expected $L/EXPECTED_MOVES.tsv --stages tracker > $L/post_trk.log 2>&1; echo "== tracker"; ok $L/post_trk.log tracker
for r in L1 F7 S1; do lb=$(echo $r | tr A-Z a-z); mkdir -p $L/post_$r/trk; ln -sfn $L/post_trk/trk/after.json $L/post_$r/trk/after.json
  ex=$(awk -F'\t' 'NR>1 && $4!=""{print $4}' $L/$r/HAND_TABLE_CHANGES.tsv 2>/dev/null | sed 's/.*-> *//' | tr A-Z a-z | sed 's/^0x//' | sort -u | paste -sd,)
  for st in pk witness; do timeout 10800 python3 $LC post $L/$r ${BP}_$lb --work $L/post_$r --base $BASE --expected $L/EXPECTED_MOVES.tsv --head-work $L/pre_$r --stages $st ${ex:+--rewitness-extra $ex} > $L/post_${r}_$st.log 2>&1
    echo "== $st $r"; ok $L/post_${r}_$st.log "$st $r"; [ -f $L/post_$r/UNEXPECTED.txt ] && mv $L/post_$r/UNEXPECTED.txt $L/post_$r/UNEXPECTED_$st.txt; done; done
echo LAND_ALL_OK
