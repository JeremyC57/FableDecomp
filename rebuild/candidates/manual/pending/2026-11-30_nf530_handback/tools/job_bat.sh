#!/usr/bin/env bash
# job_bat.sh <b>: NF530 batch gates, sequential (one VC7.1 job at a time, timeout 900 each): payloads (rows/, tests/ when present),
# strict vland HEAD v new on root_head (no header edit), HEAD / new / emitter objects, objcmp, pk_all --leaf --addrs (new + HEAD), .drectve,
# gained-symbol census (gained528 v base1 rec), slots_obj of emitters (HEAD) and new objects, derive v base1 rec, grade_src h/g JSONs, definer
# link unit + planted control. batches/<b>/EMITTERS.tsv: addr <TAB> emitter (HP28 SLOT_PDB_CLASSES witness).
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF530; W=$A/work; R=rebuild/src/compiled
b=$1; B=$A/batches/$b; E=$B/evidence; V=$W/$b; mkdir -p $E/vland $E/objcmp $E/pk $E/link $E/slots $V
ROWS="$(cat $B/rows.txt | tr '\n' ' ')"
P=""; HA=""; NA=""; for a in $ROWS; do t=""; [ -f $B/tests/${a}_test.cpp ] && t=",$B/tests/${a}_test.cpp"; P="$P $a=$B/rows/$a.cpp$t"
  HA="$HA $a=$(ls $R/*/*/*_$a.cpp | head -1)"; NA="$NA $a=$B/rows/$a.cpp"; done
timeout 900 python3 -I -B $A/hptools/mkpair.py $V/pay $P > $V/mkpair.log 2>&1
ROOTDIR=$W/root_head bash $A/hptools/grade.sh $V/pay/head $V/g/head $ROWS
ROOTDIR=$W/root_head bash $A/hptools/grade.sh $V/pay/new $V/g/new $ROWS
bash $A/hptools/job_obj.sh $V/obj_h - $HA
bash $A/hptools/job_obj.sh $V/obj_n - $NA
WA=""; for e in $(cut -f2 $B/EMITTERS.tsv | sort -u); do WA="$WA $e=$(ls $R/*/*/*_$e.cpp | head -1)"; done
bash $A/hptools/job_obj.sh $V/obj_w - $WA
for a in $ROWS; do g=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $B/rows/$a.cpp); hg=$(python3 -c "import json;print(json.load(open('$W/trk/base1/status/rec.json'))['$a'].get('self_leaf',''))")
  timeout 900 python3 -I -B $A/hptools/objcmp.py $V/obj_h/$a.obj $V/obj_n/$a.obj "$g" > $E/objcmp/$a.txt 2>&1
  timeout 900 python3 -I -B $A/hptools/pk_all.py $V/obj_n/$a.obj $a "--leaf=$g" --addrs=$W/addrs.tsv > $E/pk/pk_n_$a.txt 2>&1
  timeout 900 python3 -I -B $A/hptools/pk_all.py $V/obj_h/$a.obj $a "--leaf=$hg" --addrs=$W/addrs.tsv > $E/pk/pk_h_$a.txt 2>&1
  x=$(llvm-objdump -s -j .drectve $V/obj_h/$a.obj 2>/dev/null | tail -n +4 | md5sum); y=$(llvm-objdump -s -j .drectve $V/obj_n/$a.obj 2>/dev/null | tail -n +4 | md5sum)
  [ "$x" = "$y" ] && echo "$a drectve EQUAL" >> $E/drectve.txt || echo "$a drectve DIFF" >> $E/drectve.txt
  timeout 900 python3 -I -B $A/tools/gained528.py $W/trk/base1/status/rec.json $V/obj_h/$a.obj $V/obj_n/$a.obj >> $E/gained.txt 2>&1
  bash $A/hptools/job_gsrc.sh h_$b $a $(ls $R/*/*/*_$a.cpp | head -1) "$hg"
  bash $A/hptools/job_gsrc.sh g_$b $a $B/rows/$a.cpp "$g"; done
cut -f2 $B/EMITTERS.tsv | sort -u > $V/cen_w.txt; cp $B/rows.txt $V/cen_n.txt
RV_A=$A/rv W501_OWNER=NF530 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $A/hptools/witness501s.py slots_obj cw_$b $V/obj_w $V/cen_w.txt > $E/slots/slots_w.log 2>&1
RV_A=$A/rv W501_OWNER=NF530 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $A/hptools/witness501s.py slots_obj cn_$b $V/obj_n $V/cen_n.txt > $E/slots/slots_n.log 2>&1
for t in cw_$b cn_$b; do RV_A=$A/rv W501_OWNER=NF530 timeout 900 python3 -I -B $A/hptools/witness501s.py derive $t $W/trk/base1/status/rec.json > $E/slots/derive_$t.log 2>&1; done
echo JOBDONE > $W/bat_$b.done
