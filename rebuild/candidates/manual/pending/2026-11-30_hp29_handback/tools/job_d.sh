#!/usr/bin/env bash
# job_d.sh: Def GetSizeofClass unit (0x0045853A CObjectFamilyDef, 0x00677350 CThingBaseDef), sequential: mirrors new3 / tok3 (all HP29 headers),
# root_new3, grade_src HEAD / new, objects HEAD / new + HEAD emitters 0x0045851D / 0x006772D0, slot ingest, payloads + strict vland HEAD v new,
# hclosure + equiv real / token over the two Def headers, definer link.
# Link expectation (stated before the run, R504-8): HEAD rows define the strong stand-ins ?CObjectFamilyDef_GetSizeofClass@@YIHXZ /
# ?CThingBaseDef_GetSizeofClass@@YIHXZ; new rows define only the PDB members (strong). Set = emitters + rows: duplicates HEAD = new (0 expected),
# added 0; unresolved: the two PDB slot symbols the emitters reference GONE. Control (+ a second copy of the new 0x0045853A object): exactly
# 1 added, ?GetSizeofClass@CObjectFamilyDef@@UAEKXZ.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$B/work; R=rebuild/src/compiled
OV=$B/HEADERS/rebuild/include
python3 -I -B $B/tools/mkinc.py $W/inc_new3 $OV > $W/mkinc_new3.log 2>&1
python3 -I -B $B/tools/mkinc.py $W/inc_tok3 $OV tok > $W/mkinc_tok3.log 2>&1
INC=new3 bash $B/tools/mkroot.sh new3 >> $W/mkroot.log 2>&1
H1=$R/00/45/CObjectFamilyDef_GetSizeofClass_0045853a.cpp; H2=$R/00/67/CThingBaseDef_GetSizeofClass_00677350.cpp
bash $B/tools/job_gsrc.sh dn 0045853a $B/rows/d/0045853a.cpp '?GetSizeofClass@CObjectFamilyDef@@UAEKXZ' $OV
bash $B/tools/job_gsrc.sh dn 00677350 $B/rows/d/00677350.cpp '?GetSizeofClass@CThingBaseDef@@UAEKXZ' $OV
bash $B/tools/job_gsrc.sh dh 0045853a $H1 '?CObjectFamilyDef_GetSizeofClass@@YIHXZ'
bash $B/tools/job_gsrc.sh dh 00677350 $H2 '?CThingBaseDef_GetSizeofClass@@YIHXZ'
$B/tools/job_obj.sh $W/obj_dn $OV 0045853a=$B/rows/d/0045853a.cpp 00677350=$B/rows/d/00677350.cpp
$B/tools/job_obj.sh $W/obj_dh - 0045853a=$H1 00677350=$H2 0045851d=$R/00/45/CObjectFamilyDef_CObjectFamilyDef_0045851d.cpp 006772d0=$R/00/67/CThingBaseDef_CThingBaseDef_006772d0.cpp
printf '0045851d\n006772d0\n' > $W/cen_d.txt
RV_A=$B/rv W501_OWNER=HP29 W501_COMPILE_ONLY=1 timeout 900 python3 -I -B $B/tools/witness501s.py slots_obj cen_d $W/obj_dh $W/cen_d.txt > $W/slots_cen_d.log 2>&1
timeout 900 python3 -I -B $B/tools/mkpair.py $W/pay_d 0045853a=$B/rows/d/0045853a.cpp 00677350=$B/rows/d/00677350.cpp > $W/mkpair_d.log 2>&1
ROOTDIR=$W/root_head bash $B/tools/grade.sh $W/pay_d/head $W/g_d/head 0045853a 00677350
ROOTDIR=$W/root_new3 bash $B/tools/grade.sh $W/pay_d/new $W/g_d/new 0045853a 00677350
python3 -I -B $B/tools/hclosure.py /home/user/FableDecomp/rebuild/include $W/clos_d.txt engine/CObjectFamilyDef.h engine/CThingBaseDef.h > $W/clos_d.log 2>&1
E=$B/tools/equiv_check.py; mkdir -p $B/evidence/d
timeout 900 python3 -I -B $E $W/inc_head $W/inc_new3 $B/evidence/d/equiv_real.tsv $W/clos_d.txt > $B/evidence/d/equiv_real.log 2>&1
timeout 900 python3 -I -B $E $W/inc_head $W/inc_tok3 $B/evidence/d/equiv_tok.tsv $W/clos_d.txt > $B/evidence/d/equiv_tok.log 2>&1
L=$W/link_d; mkdir -p $L $W/plant; cp $W/obj_dn/0045853a.obj $W/plant/plant_0045853a.obj; C="$W/obj_dh/0045851d.obj $W/obj_dh/006772d0.obj"
timeout 900 python3 -I -B $B/tools/link_dups.py $L unit $C $W/obj_dh/0045853a.obj $W/obj_dh/00677350.obj -- $C $W/obj_dn/0045853a.obj $W/obj_dn/00677350.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $B/tools/link_dups.py $L control $C $W/obj_dn/0045853a.obj $W/obj_dn/00677350.obj -- $C $W/obj_dn/0045853a.obj $W/obj_dn/00677350.obj $W/plant/plant_0045853a.obj > $L/control.txt 2>&1
echo JOBDONE > $W/d.done
