#!/usr/bin/env bash
# job_o1.sh: HEAD / new row objects (A1, A3), emitter HEAD objects, pk_all --leaf (--addrs work/addrs.tsv) on new and emitter objects,
# witness501s slots_obj on the emitters. Sequential (one VC7.1 compile at a time, each under timeout 900).
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF528; W=$A/work
HA=""; NA=""; for b in A1 A3; do for a in $(cat $A/batches/$b/rows.txt); do HA="$HA $a=$(awk -F'\t' -v a=$a '$1=="row"&&$2==a{print $3}' $W/srcs.tsv)"; NA="$NA $a=$A/batches/$b/rows/$a.cpp"; done; done
bash $A/hptools/job_obj.sh $W/obj_h - $HA
bash $A/hptools/job_obj.sh $W/obj_n - $NA
mkdir -p $W/obj_w
for a in $(awk -F'\t' '$1=="wit"{print $2}' $W/srcs.tsv); do s=$(awk -F'\t' -v a=$a '$1=="wit"&&$2==a{print $3}' $W/srcs.tsv)
  x=""; [ $a = 00477cd2 ] && x=/d2inlS98
  timeout 900 python3 -I -B $A/hptools/ccl.py $s $W/obj_w/$a.obj $x > $W/obj_w/$a.log 2>&1; done
mkdir -p $A/evidence/pk
for b in A1 A3; do for a in $(cat $A/batches/$b/rows.txt); do g=$(grep -m1 '^// Leaf:' $A/batches/$b/rows/$a.cpp | awk '{print $3}')
  timeout 900 python3 -I -B $A/hptools/pk_all.py $W/obj_n/$a.obj $a "--leaf=$g" --addrs=$W/addrs.tsv > $A/evidence/pk/pk_n_$a.txt 2>&1
  timeout 900 python3 -I -B $A/hptools/pk_all.py $W/obj_h/$a.obj $a --addrs=$W/addrs.tsv > $A/evidence/pk/pk_h_$a.txt 2>&1; done; done
for a in $(awk -F'\t' '$1=="wit"{print $2}' $W/srcs.tsv); do
  timeout 900 python3 -I -B $A/hptools/pk_all.py $W/obj_w/$a.obj $a --addrs=$W/addrs.tsv > $A/evidence/pk/pk_w_$a.txt 2>&1; done
awk -F'\t' '$1=="wit"{print $2}' $W/srcs.tsv > $W/cen_w.txt
RV_A=$A/rv W501_OWNER=NF528 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $A/hptools/witness501s.py slots_obj cen_w $W/obj_w $W/cen_w.txt > $W/slots_cen_w.log 2>&1
echo JOBDONE > $W/o1.done
