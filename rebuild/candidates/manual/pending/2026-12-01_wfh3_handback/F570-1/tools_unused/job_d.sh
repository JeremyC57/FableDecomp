#!/usr/bin/env bash
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo 'LANDING_IN_PROGRESS: refused'; exit 3; }
# job_d.sh (WH2D F571-3), sequential, one compile at a time:
#  1. include mirrors inc_head / inc_new (overlay) / inc_tok (overlay + planted token in stlport/fable_deque.h); equiv_check real and token
#     over the includer closure of stlport/fable_deque.h (hclosure: 84 rows); noflag_why.
#  2. includer sample HEAD v overlay, objeq.sh each pair. Sibling opt-in definers first: every FABLE_RETAIL_STLP_QUEUE definer (0x00492973
#     + PUSH_BACK_OUTOFLINE, 0x00409FD0, 0x0040B790 + PUSH_BACK/AUX_NOINLINE, 0x0040BCA0, 0x0040C790 / 0x0040CEC0 + DEQUE_PASS22_POP,
#     0x00437800, 0x0043B570, 0x00444ED0, 0x00445390, 0x004454E0, 0x0064A639); STACK_EMPTY (0x0059686D, 0x00597B20, 0x007B3120 +
#     GUARD_FRAMEUPDATE_PASS29); FLIGHT_PASS29 (0x009130D0 + PASS22_POP / CLEAR / MSUBTRACT); one per remaining opt-in (0x0059672A
#     SIZE_PUSH/TOP_POP, 0x00599E3F TOP_POP, 0x0059A8F3 MSUBTRACT, 0x0059AC41 PUSH_BACK, 0x0059AD35 BACK_POP_BODIES/POP_BACK_AUX,
#     0x0059AFD7 COPY_CTOR/UNINIT_COPY/ORIGINAL_COPY_DISPATCH, 0x0059B576 PUSH_BACK_AUX_NOINLINE, 0x00912BA0 CLEAR); then no-opt-in
#     includers 0x004075C0, 0x004083E0 (FASTCALL), 0x00596CCE, 0x00913F30, 0x00839940.
#  3. definer link (RHP8-6). EXPECTED (stated before the run, R504-8): callee rows 0x00410ED0 (defines queue<ETutorialCategory>::pop),
#     0x00407330, 0x0040B790 (HEAD sources, no overlay) + HEAD 0x0040BB30 v the same + new 0x0040BB30: duplicates 0 -> 0, added 0 (the new
#     object's added definitions are pick-any COMDATs no other object defines). Unresolved: the new set resolves
#     ?pop@?$queue@W4ETutorialCategory@@V?$deque@...@std@@@std@@QAEXXZ against the 0x00410ED0 object; HEAD's
#     ?pop_front@?$CRetailDeque@W4ETutorialCategory@@@@QAEXXZ is unresolved (no definer): unresolved count new = HEAD - 1.
#     Control = new set + a planted second copy of the new 0x0040BB30 object: added exactly 1, ?ProcessPendingTutorials@CUserProfileManager@@QAEXXZ.
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfh3/F570-1
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; R=rebuild/src/compiled
OV=$A/HEADERS/rebuild/include; E=$W/ev_d; mkdir -p $E
src() { ls $R/*/*/*_$1.cpp; }
if [ "${SKIP1:-0}" != 1 ]; then
[ -d $W/inc_head ] || python3 -I -B $A/tools/mkinc.py $W/inc_head > $W/mkinc_head.log 2>&1
[ -d $W/inc_new ] || python3 -I -B $A/tools/mkinc.py $W/inc_new $OV > $W/mkinc_new.log 2>&1
[ -d $W/inc_tok ] || python3 -I -B $A/tools/mkinc.py $W/inc_tok $OV tok > $W/mkinc_tok.log 2>&1
cp $W/incl/fable_deque.h.txt $W/incl/union.txt
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head $W/inc_new $E/equiv_real.tsv $W/incl/union.txt > $E/equiv_real.log 2>&1
timeout 900 python3 -I -B $A/tools/equiv_check.py $W/inc_head $W/inc_tok $E/equiv_tok.tsv $W/incl/union.txt > $E/equiv_tok.log 2>&1
timeout 900 python3 -I -B $A/tools/noflag_why.py rebuild/include $W/incl/union.txt stlport/fable_deque.h > $E/noflag_fable_deque.h.txt 2>&1
fi
SAMPLE="00492973 00409fd0 0040b790 0040bca0 0040c790 0040cec0 00437800 0043b570 00444ed0 00445390 004454e0 0064a639 0059686d 00597b20 007b3120 009130d0 0059672a 00599e3f 0059a8f3 0059ac41 0059ad35 0059afd7 0059b576 00912ba0 004075c0 004083e0 00596cce 00913f30 00839940"
args=""; for a in $SAMPLE; do args="$args $a=$(src $a)"; done
bash $A/tools/job_obj.sh $W/inc_h - $args
bash $A/tools/job_obj.sh $W/inc_n $OV $args
: > $E/sample_objeq.txt
for a in $SAMPLE; do echo "$a $(OBJEQ_WORK=$W/objeq bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/objeq.sh $W/inc_h/$a.obj $W/inc_n/$a.obj | tr '\n' ' ')" >> $E/sample_objeq.txt; done
bash $A/tools/job_obj.sh $W/link_ext - 00410ed0=$(src 00410ed0) 00407330=$(src 00407330)
L=$W/link_u1; mkdir -p $L/plant
HO=$W/objs/head_0040bb30.obj; NO=$W/objs/new_0040bb30.obj
cp $NO $L/plant/plant_0040bb30.obj
C="$W/link_ext/00410ed0.obj $W/link_ext/00407330.obj $W/inc_h/0040b790.obj"
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $C $HO -- $C $NO > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $C $NO -- $C $NO $L/plant/plant_0040bb30.obj > $L/control.txt 2>&1
echo JOBDONE > $W/d.done
