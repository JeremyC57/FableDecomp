#!/bin/bash
# N1_TOOLS3 test: each fix against a replayed case, with and without its patch, then TEST_N1_TOOLS3_OK.
#   test_n1_tools3.sh WT [OUT]      (PARTS="A B C D" by default)
#     WT   a worktree of this repo with nothing changed under rebuild/ or tools/ (it is checked out detached at BASE and left there;
#          never the shared checkout). Patches the test applies are reverted at the end.
#     OUT  scratch output dir (default $S/names8/n1_tools3_test; wiped)
# Lane env: S set, the wine env (sourced here).
#   A. kit N1_DIS gated at BASE (all patches). Unpatched: KIT_N1_DIS_GATES_PASS with "NEQ 0". Patched, one run reports all three reasons,
#      and the stop is taken after step 5 (no step 6 line):
#      3d orphaned old spelling (patch 04): ??0CDataStream@@QAE@XZ loses its last address (0x00993AF0's old self) and the 8 landed definers
#         outside the kit (0x00993B20 0x00995DC0 0x00996BE0 0x00996EA0 0x00996ED0 0x00996F00 0x00996F30 0x009971A0) read ORPHAN;
#      5  NEQ_AMBIG counted (patch 05): 0x00993B50 gains the two NEQ_AMBIG ??_GCDataStream lines (its HEAD object had no such copy);
#      5  debt copy changed (patches 02 + 05): 0x00993AF0's same-key ??_GCDataStream copy is comdat_cmp DIFFERENT from HEAD's own copy.
#   B. debt_changed.py (patch 02) on A's objects: the changed copy is printed; HEAD's object against itself prints nothing; comdat_cmp
#      without options prints what it printed before the patch.
#   C. pk_all --nohome / --reach-vtables (patch 01) on A's 0x00993B50 object: without them the output is byte-identical to the unpatched
#      pk_all on every A object; booked addr: shapes grade NOHOME_EQ (GetPosition at 0x00405FA0, the vftable 0x0129A6B0 slot 2 body;
#      ??_GCDataInputStream at 0x00485420, a 30-byte ??_G calling ~CDataStream 0x00993B10) and NOHOME_NEQ (??_GCDataInputStream at
#      0x00996ED0: 36 bytes; at 0x0040EC50: equal bytes with relocations masked, but its call reaches 0x0099B510, not 0x00993B10);
#      emitter: reads NOHOME_BOOKED with the shape as its source; an unbooked copy stays NOADDR. --reach-vtables: GetPosition and
#      ??_GCDataInputStream (slot 0, through the ??_E weak-external alias) read reach=y, ??_GCDataStream (not in a stored table) reach=n.
#      Step 3n's NOHOME_BOOK apply (run alone on a scratch table): adds a line, skips a duplicate, refuses a shape that is not addr: /
#      emitter: and a second shape for a booked symbol.
#   D. lnk_gained.py moved first definers (patch 03; N1_TCP-3): five real VC7.1 links of fixtures/ (an inline Fn emitted pick-any by
#      pa / pb / pn, strong in s / k). HEAD: pa pb s. Reordered (pb first) and an Option S thin object pc (pb's unit) first: unpatched +pb,
#      patched 0 (stderr `moved`). A strong first definer k and a new pick-any first definer pn still count, patched. Without the object
#      lists the patched output equals the unpatched one on these links and on the N1_TCP link_try1 / S2_SUBDEF owner-link logs.
# The patches commit nothing; the test commits them locally (never pushed) for part A, because the gate refuses an untracked
# rebuild/oracles file (the new nohome_copies.tsv), and returns WT to BASE.
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names8/n1_tools3_test}; PARTS=${PARTS:-"A B C D"}
N=$(cd "$(dirname "$0")" && pwd); BASE=${BASE:-c89ed31778}
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT S PYTHONDONTWRITEBYTECODE=1
echo "FABLE_ROOT=$FABLE_ROOT"
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "worktree has changes under rebuild/ or tools/"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0
LT=tools/decomp_pipeline/linux_lane/lane_tools; KT=$LT/coordinator/kit; KD=rebuild/candidates/manual/pending/2026-12-15_plan3
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
reset_tree() { git checkout -q -- . 2>/dev/null; git clean -qfd -- tools rebuild ghidra_out >/dev/null 2>&1; }
patch_on() { for p in "$@"; do git apply $N/patches/$p || { echo "FAIL $p does not apply at $(git rev-parse --short HEAD)"; exit 1; }; done; }
patch_off() { git checkout -q -- tools rebuild; git clean -qfd -- tools rebuild/oracles >/dev/null 2>&1; }
ALL="01_pk_all_nohome_reach.patch 02_debt_copy_compare.patch 03_lnk_gained_moved.patch 04_orphan_check.patch 05_land_check.patch"
trap 'cd "$WT"; git checkout -q -- . 2>/dev/null; git clean -qfd -- tools rebuild ghidra_out >/dev/null 2>&1; git checkout -q --detach '$BASE EXIT
has() { case " $PARTS " in *" $1 "*) return 0;; esac; return 1; }
reset_tree; git checkout -q --detach $BASE || exit 2; echo "BASE $(git rev-parse --short=10 HEAD)"

if has A || has B || has C; then echo "== A. step 5: NEQ_AMBIG and changed debt copies (patches 02 + 04)"
A=$OUT/A; mkdir -p $A
bash $KT/land_check.sh $KD/N1_DIS $A/unpatched > $A/unpatched.log 2>&1; reset_tree
ck "A unpatched: N1_DIS passes, step 5 reads NEQ 0" "tail -1 $A/unpatched.log | grep -qx KIT_N1_DIS_GATES_PASS && grep -q 'pk_all EQ 2 NOADDR 4 NEQ 0' $A/unpatched.log"
patch_on $ALL; git add -A tools rebuild/oracles/nohome_copies.tsv && git -c user.name=t -c user.email=t@local commit -qm "local: N1_TOOLS3 test (not pushed)"
bash $KT/land_check.sh $KD/N1_DIS $A/patched > $A/patched.log 2>&1; reset_tree; git checkout -q --detach $BASE
ck "A patched: one stop after step 5, with the orphan and the pk reasons" "tail -1 $A/patched.log | grep -q '^CHAIN_STOP orphaned spellings: 8 landed objects .*; pk NEQ 4; ' && grep -q '^\[step 5\]' $A/patched.log && ! grep -q '^\[step 6\]' $A/patched.log"
ck "A patched 3d: ??0CDataStream@@QAE@XZ loses its last address; its 8 definers outside the kit read ORPHAN" "grep -qP '^\?\?0CDataStream@@QAE@XZ\t00993af0$' $A/patched/ORPHAN_SYMBOLS.txt && [ \"\$(grep -P '^\?\?0CDataStream@@QAE@XZ\t' $A/patched/ORPHANS.tsv | cut -f2,3,4 | tr '\n' ' ')\" = '00993b20	defines	ORPHAN 00995dc0	defines	ORPHAN 00996be0	defines	ORPHAN 00996ea0	defines	ORPHAN 00996ed0	defines	ORPHAN 00996f00	defines	ORPHAN 00996f30	defines	ORPHAN 009971a0	defines	ORPHAN ' ]"
ck "A patched 3d: no landed object outside the kit defines or references ??0CDataInputStream@@QAE@PAXJJ@Z" "grep -qP '^\?\?0CDataInputStream@@QAE@PAXJJ@Z\t' $A/patched/ORPHAN_SYMBOLS.txt && ! grep -qP '^\?\?0CDataInputStream@@QAE@PAXJJ@Z\t' $A/patched/ORPHANS.tsv"
ck "A patched 5: 0x00993B50 gains the two NEQ_AMBIG ??_GCDataStream lines" "[ \"\$(cat $A/patched/pk/gained_00993b50.tsv)\" = \"\$(printf '00996ea0\t??_GCDataStream@@UAEPAXI@Z\n00996ed0\t??_GCDataStream@@UAEPAXI@Z')\" ] && [ \$(grep -c '^NEQ_AMBIG' $A/patched/pk/pk_00993b50.tsv) = 2 ]"
ck "A patched 5: 0x00993AF0's same-key copy reads 'debt copy changed'" "grep -q '^00993af0 debt copy changed: ??_GCDataStream@@UAEPAXI@Z (comdat_cmp DIFFERENT' $A/patched.log && [ \$(grep -c . $A/patched/pk/gained_00993af0.tsv) = 2 ]"
ck "A patched 5: the step line counts the changed debt copy" "grep -q 'NEQ 4 (gained, NEQ_AMBIG included, of them debt copies changed: 1;' $A/patched.log"
fi

if has B; then echo "== B. debt_changed.py and comdat_cmp.py options (patch 02)"
B=$OUT/B; mkdir -p $B/d1 $B/d2; NO=$A/patched/lv/00/99/00993af0/00993af0.obj; HO=$A/patched/own_head/00993af0.obj
cp $HO $B/head_copy.obj
python3 $KT/comdat_cmp.py '??_GCDataStream@@UAEPAXI@Z' $NO $HO > $B/cmp_unpatched.txt 2>&1
patch_on 02_debt_copy_compare.patch
echo '??_GCDataStream@@UAEPAXI@Z' | python3 $KT/debt_changed.py $KD/N1_DIS 00993af0 $NO $HO $B/d1 > $B/changed.txt
echo '??_GCDataStream@@UAEPAXI@Z' | python3 $KT/debt_changed.py $KD/N1_DIS 00993af0 $HO $B/head_copy.obj $B/d2 > $B/same.txt
python3 $KT/comdat_cmp.py '??_GCDataStream@@UAEPAXI@Z' $NO $HO > $B/cmp_patched.txt 2>&1
patch_off
ck "B patched: debt_changed prints the changed copy (relocations DIFF, bytes same)" "[ \"\$(cat $B/changed.txt)\" = '??_GCDataStream@@UAEPAXI@Z' ] && grep -qP '^relocs\t2\t2\tDIFF' $B/d1/DEBTCMP_00993af0_0.txt && grep -qP '^bytes\t.*\tsame' $B/d1/DEBTCMP_00993af0_0.txt"
ck "B patched: HEAD's object against itself prints nothing (IDENTICAL)" "[ ! -s $B/same.txt ] && tail -1 $B/d2/DEBTCMP_00993af0_0.txt | grep -qx IDENTICAL"
ck "B patched: comdat_cmp without options prints what it printed unpatched" "cmp -s $B/cmp_unpatched.txt $B/cmp_patched.txt"
fi

if has C; then echo "== C. pk_all --nohome / --reach-vtables (patch 01), step 3n (patch 05)"
C=$OUT/C; mkdir -p $C; O=$A/patched/lv/00/99/00993b50/00993b50.obj; LF='??0CDataInputStream@@QAE@PBEJJ@Z'
for o in $(find $A/patched/lv $A/patched/own_head -name '*.obj' ! -name '*.t.obj'); do a=$(basename $o .obj); python3 -I -B $LT/pk_all/pk_all.py $o $a --tsv > $C/un_$a.$(basename $(dirname $o)).tsv 2>&1; done
patch_on 01_pk_all_nohome_reach.patch
same=1; for o in $(find $A/patched/lv $A/patched/own_head -name '*.obj' ! -name '*.t.obj'); do a=$(basename $o .obj); python3 -I -B $LT/pk_all/pk_all.py $o $a --tsv > $C/p_$a.$(basename $(dirname $o)).tsv 2>&1; cmp -s $C/un_$a.$(basename $(dirname $o)).tsv $C/p_$a.$(basename $(dirname $o)).tsv || same=0; done
ck "C patched: without --nohome / --reach-vtables pk_all prints what it printed unpatched ($(ls $C/un_* | wc -l) object runs)" "[ $same = 1 ]"
bk() { printf 'symbol\tshape\tsource\tnote\n'; printf '%s\n' "$@"; }
v() { python3 -I -B $LT/pk_all/pk_all.py $O 00993b50 "--leaf=$LF" --tsv --nohome=$1 | awk -F'\t' -v s="$2" '$NF==s{print $1"\t"$3"\t"$4}'; }
rv() { python3 -I -B $LT/pk_all/pk_all.py $O 00993b50 "--leaf=$LF" --tsv $1 | awk -F'\t' -v s="$2" '$NF==s{print $9}' | sort -u | tr -d '\n'; }
bk $'?GetPosition@CDataInputStream@@UBEKXZ\taddr:00405fa0\ttest\t' $'??_GCDataInputStream@@UAEPAXI@Z\taddr:00485420\ttest\t' > $C/b1.tsv
bk $'??_GCDataInputStream@@UAEPAXI@Z\taddr:00996ed0\ttest\t' > $C/b2.tsv
bk $'??_GCDataInputStream@@UAEPAXI@Z\taddr:0040ec50\ttest\t' $'?GetPosition@CDataInputStream@@UBEKXZ\temitter:00993b20\ttest\t' > $C/b3.tsv; bk > $C/b0.tsv
ck "C patched: GetPosition booked at 0x00405FA0 grades NOHOME_EQ" "[ \"\$(v $C/b1.tsv '?GetPosition@CDataInputStream@@UBEKXZ')\" = \"\$(printf 'NOHOME_EQ\t00405fa0\tnohome')\" ]"
ck "C patched: ??_GCDataInputStream booked at 0x00485420 (30 B, calls 0x00993B10) grades NOHOME_EQ" "[ \"\$(v $C/b1.tsv '??_GCDataInputStream@@UAEPAXI@Z' | cut -f1)\" = NOHOME_EQ ]"
ck "C patched: booked at 0x00996ED0 (36 B) grades NOHOME_NEQ" "[ \"\$(v $C/b2.tsv '??_GCDataInputStream@@UAEPAXI@Z' | cut -f1)\" = NOHOME_NEQ ]"
ck "C patched: booked at 0x0040EC50 (masked bytes equal, call reaches 0x0099B510) grades NOHOME_NEQ" "[ \"\$(v $C/b3.tsv '??_GCDataInputStream@@UAEPAXI@Z' | cut -f1)\" = NOHOME_NEQ ]"
ck "C patched: an emitter: booking reads NOHOME_BOOKED with the shape as its source" "[ \"\$(v $C/b3.tsv '?GetPosition@CDataInputStream@@UBEKXZ')\" = \"\$(printf 'NOHOME_BOOKED\t-\temitter:00993b20')\" ]"
ck "C patched: an unbooked copy stays NOADDR" "[ \"\$(v $C/b0.tsv '?GetPosition@CDataInputStream@@UBEKXZ' | cut -f1)\" = NOADDR ]"
ck "C patched: without --reach-vtables GetPosition / ??_GCDataInputStream read reach=n" "[ \"\$(rv '' '?GetPosition@CDataInputStream@@UBEKXZ')\$(rv '' '??_GCDataInputStream@@UAEPAXI@Z')\" = nn ]"
ck "C patched: --reach-vtables: GetPosition (slot 2) and ??_GCDataInputStream (slot 0, the ??_E alias) reach=y, ??_GCDataStream reach=n" "[ \"\$(rv --reach-vtables '?GetPosition@CDataInputStream@@UBEKXZ')\$(rv --reach-vtables '??_GCDataInputStream@@UAEPAXI@Z')\$(rv --reach-vtables '??_GCDataStream@@UAEPAXI@Z')\" = yyn ]"
patch_off; patch_on 05_land_check.patch
awk '/^if \[ -s \$NR\/NOHOME_BOOK.tsv \]/{f=1; next} f && /^PY$/{exit} f' $KT/land_check.sh > $C/apply3n.py; patch_off
mkdir -p $C/t/rebuild/oracles; printf 'symbol\tshape\tsource\tnote\n?A@@YAXXZ\taddr:00405fa0\tx\t\n' > $C/t/rebuild/oracles/nohome_copies.tsv
bk $'?B@@YAXXZ\temitter:00993b20\tk\tn' $'?A@@YAXXZ\taddr:00405fa0\tk\tdup' > $C/nb_ok.tsv; bk $'?C@@YAXXZ\t-\tk\t' > $C/nb_noshape.tsv; bk $'?A@@YAXXZ\taddr:00405fb0\tk\t' > $C/nb_other.tsv
(cd $C/t && python3 $C/apply3n.py $C/nb_ok.tsv > $C/nb_ok.out 2>&1); r1=$?; (cd $C/t && python3 $C/apply3n.py $C/nb_noshape.tsv > /dev/null 2>&1); r2=$?; (cd $C/t && python3 $C/apply3n.py $C/nb_other.tsv > /dev/null 2>&1); r3=$?
ck "C patched 3n: NOHOME_BOOK adds a line and skips a duplicate; refuses a shape-less line and a second shape" "[ $r1 = 0 ] && grep -q 'no-home bookings added 1 (already present 1 )' $C/nb_ok.out && [ \$(grep -c . $C/t/rebuild/oracles/nohome_copies.tsv) = 3 ] && [ $r2 != 0 ] && [ $r3 != 0 ]"
patch_off; fi

if has D; then echo "== D. lnk_gained.py: a first definer that only moved (patch 03)"
D=$OUT/D; mkdir -p $D/o; for f in pa pb pn s k; do python3 -I $LT/c32x/fx/cc.py $N/fixtures/$f.cpp $D/o/$f.obj > $D/o/$f.log 2>&1 || { echo "FAIL compile fixture $f"; exit 1; }; done; cp $D/o/pb.obj $D/o/pc.obj
lk() { local d=$1; shift; python3 -I $LT/c32x/work/lnk.py $D/$d $(for x in "$@"; do echo $D/o/$x.obj; done) > /dev/null 2>&1; echo $(for x in "$@"; do echo $D/o/$x.obj; done) > $D/objs_$d.txt; }
lk head pa pb s; lk reord pb pa s; lk strongfirst k pa pb s; lk newpick pn pa pb s; lk thin pc pa s
printf 'thin\tparent\npc\tpb\n' > $D/os.tsv; : > $D/ex.txt
ck "D setup: HEAD's link reports s against pa; the reordered and thin links report s against pb / pc" "grep -q 's.obj : error LNK2005: .*(?Fn@@YAHXZ) already defined in .*pa.obj' $D/head/link.log && grep -q 'already defined in .*pb.obj' $D/reord/link.log && grep -q 'already defined in .*pc.obj' $D/thin/link.log"
for d in reord strongfirst newpick thin; do python3 $KT/lnk_gained.py $D/$d/link.log $D/head/link.log $D/os.tsv $D/ex.txt > $D/$d.unpatched 2>/dev/null; done
for g in $KD/N1_TCP/logs/link_try1:LINK_owners $KD/S2_SUBDEF/logs:LINK_owners; do python3 $KT/lnk_gained.py ${g%%:*}/${g#*:}_new_lnk2005.log ${g%%:*}/${g#*:}_head_lnk2005.log > $D/$(basename $(dirname ${g%%:*})).log_unpatched 2>/dev/null; done
patch_on 03_lnk_gained_moved.patch
for d in reord strongfirst newpick thin; do python3 $KT/lnk_gained.py $D/$d/link.log $D/head/link.log $D/os.tsv $D/ex.txt --new-objs=$D/objs_$d.txt --head-objs=$D/objs_head.txt > $D/$d.patched 2> $D/$d.patched.err
  python3 $KT/lnk_gained.py $D/$d/link.log $D/head/link.log $D/os.tsv $D/ex.txt > $D/$d.patched_nolist 2>/dev/null; done
for g in $KD/N1_TCP/logs/link_try1:LINK_owners $KD/S2_SUBDEF/logs:LINK_owners; do python3 $KT/lnk_gained.py ${g%%:*}/${g#*:}_new_lnk2005.log ${g%%:*}/${g#*:}_head_lnk2005.log > $D/$(basename $(dirname ${g%%:*})).log_patched 2>/dev/null; done
patch_off
ck "D unpatched: the reordered link reads +pb gained" "[ \"\$(cat $D/reord.unpatched)\" = \"\$(printf '?Fn@@YAHXZ\t+pb')\" ]"
ck "D unpatched: the thin stand-in link reads +pb gained" "[ \"\$(cat $D/thin.unpatched)\" = \"\$(printf '?Fn@@YAHXZ\t+pb')\" ]"
ck "D patched: reordered and thin read 0 gained, each with a 'moved' line" "[ ! -s $D/reord.patched ] && [ ! -s $D/thin.patched ] && grep -q '^moved .*+pb' $D/reord.patched.err && grep -q '^moved .*+pb' $D/thin.patched.err"
ck "D patched: a strong first definer still counts (+k, and +pb, which now reports)" "[ \"\$(cat $D/strongfirst.patched)\" = \"\$(printf '?Fn@@YAHXZ\t+k\n?Fn@@YAHXZ\t+pb')\" ]"
ck "D patched: a new pick-any first definer still counts (+pn)" "[ \"\$(cat $D/newpick.patched)\" = \"\$(printf '?Fn@@YAHXZ\t+pn')\" ]"
nl=1; for d in reord strongfirst newpick thin; do cmp -s $D/$d.unpatched $D/$d.patched_nolist || nl=0; done
ck "D patched: without object lists the output equals unpatched (4 links)" "[ $nl = 1 ]"
ck "D patched: without object lists the N1_TCP link_try1 and S2_SUBDEF logs read as unpatched" "cmp -s $D/logs.log_unpatched $D/logs.log_patched && cmp -s $D/S2_SUBDEF.log_unpatched $D/S2_SUBDEF.log_patched && [ -s $D/logs.log_patched ] && [ -s $D/S2_SUBDEF.log_patched ]"
ck "D patched: land_check.sh parses" "patch_on $ALL; bash -n $KT/land_check.sh; r=\$?; patch_off; [ \$r = 0 ]"
fi

echo "fails $fails"; [ $fails = 0 ] && echo TEST_N1_TOOLS3_OK
