#!/bin/bash
# tools02i test: land_check step 3c (kit/self_multi_check.py): one name, one address on self_symbols, and descriptive_names follows a
# respell; then TEST_TOOLS02I_OK.
#   test_tools02i.sh WT [OUT]
#     WT   a worktree of this repo (never the shared checkout); only read (git show), nothing in it changes
#     OUT  scratch output dir (default $S/names3/tools02i_test; wiped)
# Cases:
#   A synthetic tables: no change passes; a kit line that gives a symbol a second address stops; a HEAD conflict left as it is passes
#     (baseline); a HEAD conflict that gains a third address stops; SELF_MULTI_OK.tsv excuses the pair; a respell that leaves the
#     descriptive line on the old spelling stops; deleting the line passes
#   B real tables: the V01 landing f63f684ce8 against its parent. The check stops on 0x004C6FB0 (descriptive_names still spelt
#     ??0CMessageBase@@QAE@XZ, the line V01 missed) and on nothing else in part A's sense; the current tip against itself passes with the
#     baseline count (1,032 at the census)
#   C the patched land_check.sh runs the check in step 3, after the descriptive step and before 3b
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02i_test}; N=$(cd "$(dirname "$0")" && pwd)
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
KT=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
mkdir -p $OUT/t; (cd "$WT" && tar cf - $KT/land_check.sh) | (cd $OUT/t && tar xf -)
(cd $OUT/t && patch -s -p1 < $N/patches/01_self_multi_check.patch) || { echo "FAIL patch 01 does not apply to the tip's land_check.sh"; exit 1; }
C="python3 $OUT/t/$KT/self_multi_check.py"
hdr='address\tsymbol\tstatus\tleaf_given\n'
printf "${hdr}00401000\t?f@@YAXXZ\tMATCH\t?f@@YAXXZ\n00402000\t?g@@YAXXZ\tMATCH\t?g@@YAXXZ\n00403000\t?h@@YAXXZ\tMATCH\t?h@@YAXXZ\n00404000\t?h@@YAXXZ\tMATCH\t?h@@YAXXZ\n" > $OUT/head.tsv
printf 'address\tsymbol\tbasis\tnote\n00402000\t?g@@YAXXZ\tstyle\tmade up\n' > $OUT/desc.tsv
run() { $C $OUT/head.tsv $1 $2 ${3:-} > $OUT/$4.log 2>&1; echo $? > $OUT/$4.rc; }
echo "== A. synthetic"
run $OUT/head.tsv $OUT/desc.tsv '' A1; ck "A1 no change passes (HEAD baseline 1 conflict)" "[ \$(cat $OUT/A1.rc) = 0 ] && grep -q 'HEAD 1, now 1' $OUT/A1.log"
sed 's/^00402000\t?g@@YAXXZ/00402000\t?f@@YAXXZ/' $OUT/head.tsv > $OUT/a2.tsv; printf 'address\tsymbol\tbasis\tnote\n' > $OUT/desc0.tsv
run $OUT/a2.tsv $OUT/desc0.tsv '' A2; ck "A2 a respell onto a name another address has stops" "[ \$(cat $OUT/A2.rc) = 1 ] && grep -q '^A ?f@@YAXXZ' $OUT/A2.log"
{ cat $OUT/head.tsv; printf '00405000\t?h@@YAXXZ\tMATCH\t?h@@YAXXZ\n'; } > $OUT/a3.tsv
run $OUT/a3.tsv $OUT/desc.tsv '' A3; ck "A3 a HEAD conflict that gains an address stops" "[ \$(cat $OUT/A3.rc) = 1 ] && grep -q 'gained 00405000' $OUT/A3.log"
printf 'symbol\taddress\treason\n?h@@YAXXZ\t00405000\ttest: an excused pair\n' > $OUT/ok.tsv
run $OUT/a3.tsv $OUT/desc.tsv $OUT/ok.tsv A4; ck "A4 SELF_MULTI_OK.tsv excuses the pair" "[ \$(cat $OUT/A4.rc) = 0 ]"
sed 's/^00402000\t?g@@YAXXZ\tMATCH\t?g@@YAXXZ/00402000\t?g@N@@YAXXZ\tMATCH\t?g@N@@YAXXZ/' $OUT/head.tsv > $OUT/a5.tsv
run $OUT/a5.tsv $OUT/desc.tsv '' A5; ck "A5 a respell that leaves descriptive_names on the old spelling stops" "[ \$(cat $OUT/A5.rc) = 1 ] && grep -q '^B 00402000' $OUT/A5.log"
run $OUT/a5.tsv $OUT/desc0.tsv '' A6; ck "A6 the same respell with the descriptive line deleted passes" "[ \$(cat $OUT/A6.rc) = 0 ]"
echo "== B. real tables"
for c in f63f684ce8^ f63f684ce8; do t=$(echo $c | tr -d '^'); [ "$c" = "$t" ] && n=v01 || n=v01_parent
  git -C "$WT" show $c:rebuild/oracles/self_symbols.tsv > $OUT/ss_$n.tsv; git -C "$WT" show $c:rebuild/oracles/descriptive_names.tsv > $OUT/dn_$n.tsv; done
$C $OUT/ss_v01_parent.tsv $OUT/ss_v01.tsv $OUT/dn_v01.tsv > $OUT/B1.log 2>&1; echo $? > $OUT/B1.rc
ck "B1 V01's landing stops on 0x004C6FB0's descriptive line" "[ \$(cat $OUT/B1.rc) = 1 ] && grep -q '^B 004c6fb0: descriptive_names still spells ??0CMessageBase@@QAE@XZ, not the self' $OUT/B1.log"
ck "B1 and on no other address" "[ \$(grep -c '^[AB] ' $OUT/B1.log) = 1 ]"
git -C "$WT" show HEAD:rebuild/oracles/self_symbols.tsv > $OUT/ss_tip.tsv; git -C "$WT" show HEAD:rebuild/oracles/descriptive_names.tsv > $OUT/dn_tip.tsv
$C $OUT/ss_tip.tsv $OUT/ss_tip.tsv $OUT/dn_tip.tsv > $OUT/B2.log 2>&1; echo $? > $OUT/B2.rc
ck "B2 the tip against itself passes and prints the baseline" "[ \$(cat $OUT/B2.rc) = 0 ] && grep -q 'self_symbols symbols at 2+ addresses: HEAD [0-9]*, now' $OUT/B2.log"
head -1 $OUT/B2.log
echo "== C. land_check.sh"
LC=$OUT/t/$KT/land_check.sh
a=$(grep -n "print('descriptive lines added/replaced'" $LC | cut -d: -f1); b=$(grep -n 'self_multi_check.py' $LC | tail -1 | cut -d: -f1); c=$(grep -n '^step 3b' $LC | cut -d: -f1)
ck "C step 3c runs after the descriptive step and before 3b, and stops the chain" "[ $a -lt $b ] && [ $b -lt $c ] && sed -n ${b}p $LC | grep -q 'stop \"self_multi_check'"
[ $fails -eq 0 ] && echo TEST_TOOLS02I_OK || { echo "TEST_TOOLS02I_FAILED $fails"; exit 1; }
