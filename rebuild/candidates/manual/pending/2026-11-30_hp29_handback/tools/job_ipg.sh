#!/usr/bin/env bash
# job_ipg.sh: HP29 item 1 CIntelligentPointer unit gates, sequential (one VC7.1 job at a time): HEAD include mirror + root, payloads (mkpair),
# strict vland HEAD v new (both root_head: no header edited), HEAD / new row objects, HEAD witness (vftable emitter) objects, slot ingest,
# then the definer link HEAD v new and the control.
# Link expectation (stated before the run, R504-8): HEAD row objects define the strong stand-ins ?CIntelligentPointer_ScalarDeletingDestructor@@YIPAXPAXHI@Z
# (12 rows) and ?CIntelligentPointer_scalar_deleting_destructor@@YIPAXPAUCIntelligentPointer@@HI@Z (3 rows): HEAD set duplicates include
# those two symbols; the new rows define only pick-any ??_G / ??_E / ??_7 COMDATs, so new set: those two gone, added 0.
# Control (new set + the HEAD objects of 0x0065D7BA and 0x006548A5, which both define the first stand-in strong): exactly 1 duplicate added,
# ?CIntelligentPointer_ScalarDeletingDestructor@@YIPAXPAXHI@Z. Pick-any control (new set + a second copy of the new 0x0065D7BA object): 0 added.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work
ROWS=$(cut -f2 $B/ip_pairs.tsv | tr '\n' ' ')
[ -d $W/inc_head ] || python3 -I -B $B/tools/mkinc.py $W/inc_head > $W/mkinc_head.log 2>&1
[ -d $W/root_head ] || bash $B/tools/mkroot.sh head > $W/mkroot.log 2>&1
ARGS=""; for a in $ROWS; do ARGS="$ARGS $a=$B/rows/ip/$a.cpp"; done
timeout 900 python3 -I -B $B/tools/mkpair.py $W/pay_ip $ARGS > $W/mkpair_ip.log 2>&1
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_ip/head $W/g_ip/head $ROWS
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_ip/new $W/g_ip/new $ROWS
HA=""; NA=""; for a in $ROWS; do HA="$HA $a=$(awk -F'\t' -v a=$a '$1=="row" && $2==a{print $3}' $W/ip_srcs.tsv)"; NA="$NA $a=$B/rows/ip/$a.cpp"; done
$B/tools/job_obj.sh $W/obj_iph - $HA
$B/tools/job_obj.sh $W/obj_ipn - $NA
WA=""; for w in $(awk -F'\t' '$1=="wit" && $2!="009456a0"{print $2}' $W/ip_srcs.tsv); do WA="$WA $w=$(awk -F'\t' -v a=$w '$1=="wit" && $2==a{print $3}' $W/ip_srcs.tsv)"; done
$B/tools/job_obj.sh $W/obj_ipw - $WA
timeout 900 python3 -I -B $B/tools/ccl.py $(awk -F'\t' '$2=="009456a0"{print $3}' $W/ip_srcs.tsv) $W/obj_ipw/009456a0.obj /Gr > $W/obj_ipw/009456a0.log 2>&1
awk -F'\t' '$1=="wit"{print $2}' $W/ip_srcs.tsv > $W/cen_ip.txt
RV_A=$B/rv W501_OWNER=HP29 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $B/tools/witness501s.py slots_obj cen_ip $W/obj_ipw $W/cen_ip.txt > $W/slots_cen_ip.log 2>&1
L=$W/link_ip; mkdir -p $L $W/plant; cp $W/obj_ipn/0065d7ba.obj $W/plant/plant_0065d7ba.obj
C=$(ls $W/obj_ipw/*.obj | tr '\n' ' '); H=""; N=""; for a in $ROWS; do H="$H $W/obj_iph/$a.obj"; N="$N $W/obj_ipn/$a.obj"; done
timeout 900 python3 -I -B $B/tools/link_dups.py $L unit $C $H -- $C $N > $L/unit.txt 2>&1
timeout 900 python3 -I -B $B/tools/link_dups.py $L control $C $N -- $C $N $W/obj_iph/0065d7ba.obj $W/obj_iph/006548a5.obj > $L/control.txt 2>&1
timeout 900 python3 -I -B $B/tools/link_dups.py $L pickany $C $N -- $C $N $W/plant/plant_0065d7ba.obj > $L/pickany.txt 2>&1
echo JOBDONE > $W/ipg.done
