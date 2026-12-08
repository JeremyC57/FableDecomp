#!/bin/bash
# ngates.sh <newrun> <respell runs...>: new-row gates on $A/lvw_<newrun>: pknew, relocsym2, objcheck9 (respell selves), vtsim (respell runs applied), hdr (if HEADERS)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; shift; n=$(basename $R); L=$A/lvw_$n
bash $A/tools/pknew.sh $R $L > /dev/null
(cd $A && python3 tools/relocsym2.py $R $L > $R/logs/relocs.txt 2>&1); echo "relocsym: $(tail -1 $R/logs/relocs.txt)"
ex=""; for r in "$@"; do ex="$ex $r/SELF_SYMBOLS.tsv"; done
(cd $W && python3 $T/coordinator/objcheck9.py $R/payload.json $L $ex > $R/OBJCHECK9.txt 2>&1); echo "objcheck9: $(tail -1 $R/OBJCHECK9.txt)"
objs=$(for a in $(cat $R/rows.txt); do find $L -name "$a.obj"; done)
bash $A/tools/vtsim.sh "$*" $objs > $R/logs/vtgate2.txt 2>&1; echo "vtgate2: $(tail -1 $R/logs/vtgate2.txt)"
python3 $S/w23/tools/vtgate2.py $objs > $R/logs/vtgate2_head.txt 2>&1; echo "vtgate2 at HEAD: $(grep -c ' BAD ' $R/logs/vtgate2_head.txt) BAD slots"
[ -d $R/HEADERS ] && bash $A/tools/hdr.sh $R | tail -1
cat $R/PK_post.tsv
