#!/usr/bin/env bash
# job_i2g.sh: item 2 gates, sequential (one VC7.1 job at a time, each under timeout 900).
#  objects: HEAD binders + the stand-in siblings 0x004431C0 / 0x00443BD0 / 0x00443C10 + the four DeleteData rows (link set);
#  strict vland HEAD v new (binders: root_head both, no header in their input changes; 0x0043B570: root_head v root_new);
#  objcmp HEAD v new; pk_all --leaf on every new binder object; definer link (expectation in evidence/i2/EXPECT_link.txt, stated first).
A=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; W=$A/work; R=rebuild/src/compiled/00/44
B="00443190 004431f0 00443220 00443c50 00443ca0"
INC=head bash $A/tools/mkroot.sh head > $W/mkroot.log 2>&1; INC=new bash $A/tools/mkroot.sh new >> $W/mkroot.log 2>&1
$A/tools/job_obj.sh $W/obj_bh - 00443190=$R/CRecordWithEntryList_CRecordWithEntryList_00443190.cpp 004431f0=$R/CRecordWithTwoLists_CRecordWithTwoLists_004431f0.cpp \
  00443220=$R/CDerived00443220_CDerived00443220_00443220.cpp 00443c50=$R/CRecordWithTwoLists_scalardeletingdestructor_00443c50.cpp \
  00443ca0=$R/CRecordWithTwoListsB_scalardeletingdestructor_00443ca0.cpp
SIB=""; for a in 004431c0 00443bd0 00443c10 00444d90 00444dd0 00444e10 00444e50; do f=$(ls $R/*_$a.cpp | head -1); SIB="$SIB $a=$f"; done
$A/tools/job_obj.sh $W/obj_sib - $SIB
P=""; for a in $B; do P="$P $a=$A/rows/b/$a.cpp"; done
timeout 900 python3 -I -B $A/tools/mkpair.py $W/pay_b $P > $W/mkpair_b.log 2>&1
timeout 900 python3 -I -B $A/tools/mkpair.py $W/pay_i2 0043b570=$A/rows/i2/0043b570.cpp > $W/mkpair_i2.log 2>&1
ROOTDIR=$W/root_head bash $A/tools/grade.sh $W/pay_b/head $W/g_b/head $B
ROOTDIR=$W/root_head bash $A/tools/grade.sh $W/pay_b/new $W/g_b/new $B
ROOTDIR=$W/root_head bash $A/tools/grade.sh $W/pay_i2/head $W/g_i2/head 0043b570
ROOTDIR=$W/root_new bash $A/tools/grade.sh $W/pay_i2/new $W/g_i2/new 0043b570
mkdir -p $A/evidence/i2/objcmp $A/evidence/i2/pk
for a in $B; do
  g=$(grep -m1 '^// Leaf:' $A/rows/b/$a.cpp | awk '{print $3}')
  timeout 900 python3 -I -B $A/tools/objcmp.py $W/obj_bh/$a.obj $W/obj_bn/$a.obj "$g" > $A/evidence/i2/objcmp/$a.txt 2>&1
  timeout 900 python3 -I -B $A/tools/pk_all.py $W/obj_bn/$a.obj $a "--leaf=$g" --addrs=$W/addrs_i2.tsv > $A/evidence/i2/pk/pk_n_$a.txt 2>&1
done
L='??0CPlayerGui@@QAE@ABVCMainGameComponent@@AAVCWorld@@AAVCGamePlayerInterface@@AAVCPlayerManager@@ABVCGraphicDataBank@@@Z'
timeout 900 python3 -I -B $A/tools/objcmp.py $W/obj_i2h/0043b570.obj $W/obj_i2n/0043b570.obj "$L" > $A/evidence/i2/objcmp/0043b570.txt 2>&1
K=$W/link_i2; mkdir -p $K $W/plant; cp $W/obj_bn/00443190.obj $W/plant/plant_00443190.obj
S7="$W/obj_sib/004431c0.obj $W/obj_sib/00443bd0.obj $W/obj_sib/00443c10.obj $W/obj_sib/00444d90.obj $W/obj_sib/00444dd0.obj $W/obj_sib/00444e10.obj $W/obj_sib/00444e50.obj"
H="$W/obj_i2h/0043b570.obj"; for a in $B; do H="$H $W/obj_bh/$a.obj"; done
N="$W/obj_i2n/0043b570.obj"; for a in $B; do N="$N $W/obj_bn/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $K unit $S7 $H -- $S7 $N > $K/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $K control $S7 $N -- $S7 $N $W/plant/plant_00443190.obj > $K/control.txt 2>&1
echo JOBDONE > $W/i2g.done
