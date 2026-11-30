#!/usr/bin/env bash
# job_i2g.sh: item 2 gates, sequential: mirrors (new2 = repo + all three HP28 headers; tok2 = with tokens), root_new2, payloads, strict
# vland HEAD v new, HEAD census objects of the slot emitters 0x00431E40 / 0x0045851D and the callee 0x0046C2A4, slot ingest,
# hclosure + equiv over CFrontEndDef.h / CObjectFamilyDef.h, then the definer link HEAD v new + control.
# Link expectation (stated first, R504-8): the unit's only strong DEF changes are its two selves (objcmp), each defined once:
# duplicates new = HEAD, added 0; unresolved: ?GetSizeofClass@CFrontEndDef@@UAEKXZ and ?Transfer@CObjectFamilyDef@@UAEXAAVCPersistContext@@@Z
# (the emitters' slot symbols) GONE, nothing new; control (+ a second copy of the new 0x00431E30 object) adds exactly 1 duplicate,
# ?GetSizeofClass@CFrontEndDef@@UAEKXZ.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work; R=rebuild/src/compiled
python3 -I -B $B/tools/mkinc.py $W/inc_new2 $B/HEADERS/rebuild/include > $W/mkinc_new2.log 2>&1
python3 -I -B $B/tools/mkinc.py $W/inc_tok2 $B/HEADERS/rebuild/include tok > $W/mkinc_tok2.log 2>&1
INC=new2 bash $B/tools/mkroot.sh new2 >> $W/mkroot.log 2>&1
timeout 900 python3 -I -B $B/tools/mkpair.py $W/pay_i2 00431e30=$B/rows/i2/00431e30.cpp 0046c294=$B/rows/i2/0046c294.cpp > $W/mkpair_i2.log 2>&1
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_i2/head $W/g_i2/head 00431e30 0046c294
ROOTDIR=$W/root_new2 bash $B/tools/grade.sh $W/pay_i2/new $W/g_i2/new 00431e30 0046c294
$B/tools/job_obj.sh $W/obj_cen2 - 00431e40=$R/00/43/CFrontEndDef_scalardeletingdestructor_00431e40.cpp 0045851d=$R/00/45/CObjectFamilyDef_CObjectFamilyDef_0045851d.cpp 0046c2a4=$R/00/46/CPersistContext_TransferBinary0046c2a4_0046c2a4.cpp
printf '00431e40\n0045851d\n' > $W/cen2.txt
RV_A=$B/rv W501_OWNER=HP28 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $B/tools/witness501s.py slots_obj cen2 $W/obj_cen2 $W/cen2.txt > $W/slots_cen2.log 2>&1
python3 -I -B $B/tools/hclosure.py $W/inc_head $W/clos_i2.txt engine/CFrontEndDef.h engine/CObjectFamilyDef.h > $W/clos_i2.log 2>&1
E=$B/tools/equiv_check.py
timeout 900 python3 -I -B $E $W/inc_head $W/inc_new2 $B/evidence/i2/equiv_real.tsv $W/clos_i2.txt > $B/evidence/i2/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $W/inc_head $W/inc_tok2 $B/evidence/i2/equiv_tok.tsv $W/clos_i2.txt > $B/evidence/i2/equiv_tok.log 2>&1
O=$W/obj_cen2; C="$O/00431e40.obj $O/0045851d.obj $O/0046c2a4.obj"; L=$W/link2; mkdir -p $L; cp $W/obj_n2/00431e30.obj $W/plant/plant_00431e30.obj
timeout 900 python3 -I -B $B/tools/link_dups.py $L unit $C $W/obj_h2/00431e30.obj $W/obj_h2/0046c294.obj -- $C $W/obj_n2/00431e30.obj $W/obj_n2/0046c294.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $B/tools/link_dups.py $L control $C $W/obj_n2/00431e30.obj $W/obj_n2/0046c294.obj -- $C $W/obj_n2/00431e30.obj $W/obj_n2/0046c294.obj $W/plant/plant_00431e30.obj > $L/control.txt 2>&1
echo JOBDONE > $W/i2g.done
