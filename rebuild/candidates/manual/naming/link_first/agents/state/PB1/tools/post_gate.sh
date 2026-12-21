#!/bin/bash
# post_gate.sh KIT KDIR : after GATES_PASS, scrubbed log -> logs/land_check.log, README rewritten at the gate base
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_pb1.env; KIT=$1; KD=$2; O=$FABLE_KITS_OUT/$KIT; L=$FABLE_P5_WORK/gate/$KIT.log
grep -q "KIT_${KIT}_GATES_PASS" $L || { echo "no pass in $L"; exit 1; }
B=$(cat $FABLE_P5_WORK/kitwork/$KIT/BASE)
sed -e "s#$S#\$S#g" -e 's#/tmp/claude[^ ]*#<scratch>#g' $L > $O/logs/land_check.log
python3 - $KD/META.json "$B" "$KIT" <<'PY'
import json,sys; m=json.load(open(sys.argv[1])); m['gate']='Gated at %s: `KIT_%s_GATES_PASS` (`logs/land_check.log`).'%(sys.argv[2],sys.argv[3]); json.dump(m,open(sys.argv[1],'w'),indent=1)
PY
[ $(grep -c . $KD/LOCAL_MODEL_CLEANUP.tsv 2>/dev/null || echo 0) -gt 1 ] && cp $KD/LOCAL_MODEL_CLEANUP.tsv $O/ && echo "LOCAL_MODEL_CLEANUP.tsv copied (ship with SHIP_HDRMODEL_OK=1)"
python3 $S/p9_pb1/tools/finish_pb1.py $KIT $KD > /dev/null
grep -c "/tmp/claude" -r $O | grep -v ':0' ; find $O -size +400k; grep -n "Built at\|Gated" $O/README.md | cut -c1-200
