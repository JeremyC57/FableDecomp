# seqR.sh KDIR KIT : slot check, pre-check and gate of a kit whose tests, copies and step 5 / 6b have passed
source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/$1; cd $W
{ python3 $LT/link_first/coordinator/slot_name_check.py $S/codex_review/kits/$2 2>&1 | tail -4; bash $T/pre.sh $2 4; echo POST_DONE $2; } >> $D/post.log 2>&1
grep -q PRECHECK_PASS $D/post.log && bash $T/gate.sh $2 > $D/gate.out 2>&1; echo SEQR_DONE >> $D/post.log
