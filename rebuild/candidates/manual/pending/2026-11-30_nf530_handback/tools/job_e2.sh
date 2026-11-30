#!/usr/bin/env bash
# job_e2.sh: the emitter probe (advisor): HEAD object of each remaining pair's vftable emitter, then pk_all --addrs=work/addrs_all.tsv
# (each ??_G<T> mapped to its row address): an EQ ??_G copy proves the header + that emitter's preamble reproduce retail. Sequential.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work
mkdir -p $W/obj_e2 $A/evidence/emitter
while IFS=$'\t' read a w s fl; do
  timeout 900 python3 -I -B $A/hptools/ccl.py $s $W/obj_e2/$w.obj > $W/obj_e2/$w.log 2>&1
  timeout 900 python3 -I -B $A/hptools/pk_all.py $W/obj_e2/$w.obj $w --addrs=$W/addrs_all.tsv > $A/evidence/emitter/pk_$w.txt 2>&1
  echo "$a $w $(grep -F "??_G" $A/evidence/emitter/pk_$w.txt | grep -F "$(awk -F'\t' -v a=$a '$2==a{print $1}' $W/addrs_all.tsv)" | head -1 | cut -c1-140)" >> $A/evidence/emitter/SUMMARY.txt
done < $W/srcs_e2.tsv
echo JOBDONE > $W/e2.done
