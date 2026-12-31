#!/bin/bash
# ready.sh KIT: one line per check of a built kit, with the counts that stop a gate; ends READY (exit 0) or NOT READY (exit 1). gatew.sh, gateh.sh and shaonly.sh stop on it.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; K=$KITS/$N; X=$L/s56_$N; bad=0; c() { printf '%-28s %s\n' "$1" "$2"; [ "$2" = "$3" ] || { bad=1; echo "   ^^^ expected $3"; }; }
c "tests failed" "$(sed -n 's/.*rows, \([0-9]*\) not PASS.*/\1/p' $L/$N.kt.log | tail -n1)" 0
c "pre-check" "$(tail -n1 $L/$N.precheck.log | grep -o PRECHECK_PASS)" PRECHECK_PASS
# a STOP line is not counted when the gate's own harmless_copy.py passes that copy now, on the present stage (stopok.py; main 2026-12-27); every other one counts. No output of stopok.py = not ready. STOPOK_TEST: another DIFFCOPY_OK.txt, for the test only
SO=$(python3 $L/v12/one03/t/stopok.py $N ${STOPOK_TEST:-}); grep -v '^stops ' <<< "$SO" | grep . | sed 's/^/   /'
c "STOP lines in step56 log" "$(tail -n1 <<< "$SO" | sed -n 's/^stops //p')" 0   # STOP NOADDR too: a pick-any copy without an address that the row reaches; gate step 5 stops on it, bind it with a HAND line
c "strongdef exit code" "$(grep -o '^strongdef exit [0-9]*' $L/$N.step56.log)" "strongdef exit 0"
c "step56 ran 6b, 6, used" "$(grep -c '^strong-definition pre-check\|^new-self check\|^step6 .*exit 0\|^usedcopies exit [01]$' $L/$N.step56.log)" 4
c "step 6: rows stopped" "$(grep -c '^STOP6' $L/$N.step56.log)" 0
c "tables without VT_GONE line" "$(python3 $L/v12/one03/t/vtleft.py $K/VT_GONE.tsv $K/rows.txt "$X/own_head/{a}.obj" "$X/lv/{b}/{c}/{a}/{a}.obj" | tee $X/VTLEFT.txt | tail -n1)" "vtleft 0"   # BUILDER_BRIEF_2 point 12
grep 'agreed:' $X/VTLEFT.txt | sed 's/^/   AGREED CASE: /'
c "CLASH in STRONGDEF" "$(grep -c '^CLASH' $X/STRONGDEF.txt)" 0
c "OUTSIDE copies listed" "$(bash $L/v12/one03/t/outsideok.sh $K $X $L/$N.step56.log)" 0   # more than 0 only with SHIP_UNUSED_OK=1 and DIFFCOPY_OK.txt (main, 2026-12-27)
c "BAD call targets" "$(sed -n 's/^CALLTARGETS.*references, \([0-9]*\) BAD, \([0-9]*\) BAD VALUE.*names without.*/\1+\2/p' $X/CALLTARGETS.txt)" 0+0
OK=$L/k/$N/USED_OK.txt; [ -f $OK ] || OK=/dev/null     # USED_OK.txt: rows whose used differing copies the README names as open work, one address a line
c "used copies that differ" "$(awk -F'\t' '$5 ~ /^USED/' $L/$N.usedcopies.log | grep -v -F -f <(grep . $OK || echo NONE) | wc -l)" 0
[ $OK = /dev/null ] || echo "   left out, named in the README as open work: $(tr '\n' ' ' < $OK) ($(awk -F'\t' '$5 ~ /^USED/' $L/$N.usedcopies.log | grep -c -F -f $OK) copies)"
c "NOOBJ in used copies" "$(grep -c NOOBJ $L/$N.usedcopies.log)" 0
# main, 2026-12-27: exactly the new rows (newrows.py) are not measured: they have no HEAD object; each one is printed
NW=$(python3 $L/v12/one03/t/newrows.py $K) || { bad=1; echo "   ^^^ newrows.py stopped"; }; for a in $NW; do echo "   NEW ROW, no HEAD side: $a"; done
c "not measured, by row" "$(sed -n 's/^SELECTION_CHANGE \([0-9a-f]\{8\}\) not measured.*/\1/p' $L/$N.step56.log | sort -u | tr '\n' ' ')" "$(echo $NW | tr ' ' '\n' | grep . | sort -u | tr '\n' ' ')"
c "SELECTION not measured" "$(sed -n 's/.*changed, \([0-9]*\) not measured.*/\1/p' $L/$N.step56.log | tail -n1)" $(echo $NW | wc -w)
# gate step 7d as it is on FullDecomp (main, 2026-12-27 20:38): the tool of wt_coord, not the build tree's; strong -> pick-any without a HOME_CHANGE.tsv line stops
python3 $S/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py --report $K $X/selection_in.tsv > $X/SELECTION_NOW.txt 2>&1; c "selection report (7d) exit" "$?" 0
c "LEFT.tsv lines" "$(bash $L/v12/one03/t/leftck.sh $N | grep -c .)" 0     # k/KIT/LEFT_OK.txt: whole lines of LEFT.tsv that the README names as open work and main agreed to
[ -s $L/k/$N/LEFT_OK.txt ] && echo "   LEFT lines named in the README: $(cut -c1-120 $L/k/$N/LEFT_OK.txt)"
c "scratch paths" "$(grep -rl '/tmp/claude' $K | wc -l)" 0
c "stage against FILES" "$(diff <(cd $K/stage; find . -type f | cut -c3- | sort) <(tail -n+2 $K/FILES.tsv | awk -F'\t' '$5!="delete"' | cut -f1 | sort) | grep -c '^[<>]')" 0
c "deleted files left over" "$(tail -n+2 $K/FILES.tsv | awk -F'\t' '$5=="delete"{print $1}' | while read f; do [ -e $K/stage/$f ] && echo "$f"; h=$(sed -E 's#.*/##; s#\.#\\.#g' <<< "$f"); grep -rlE "^[ 	]*#[ 	]*include[^\n]*$h" $K/stage; done | wc -l)" 0   # a file that the kit deletes stands in the stage or is still included by a staged file
bash $L/v12/one03/t/accessdef.sh $N > /dev/null; c "access of names (def)" "$(tail -n1 $X/ACCESSDEF.txt)" "accessdef 0"   # main, 2026-12-27: also of names that an object defines
echo "HEAD debt lines: $(grep -c 'HEAD debt' $L/$N.step56.log); unused copies that differ: $(awk -F'\t' '$5=="unused" && $6 ~ /DIFF/' $L/$N.usedcopies.log | wc -l); NONAME: $(grep -c NONAME $L/$N.usedcopies.log)"
[ $bad = 0 ] && { echo "$N READY"; exit 0; } || { echo "$N NOT READY"; exit 1; }
