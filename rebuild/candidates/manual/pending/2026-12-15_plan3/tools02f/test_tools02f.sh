#!/bin/bash
# tools02f test: each patch against a replayed case, with and without it, then TEST_TOOLS02F_OK.
#   test_tools02f.sh WT [OUT]      (PARTS="A B C D E F" by default)
#     WT   a worktree of this repo with nothing changed under rebuild/ or tools/ (it is checked out detached at the commits below and
#          left at BASE; never the shared checkout). Patches the test applies are reverted at the end.
#     OUT  scratch output dir (default $S/names3/tools02f_test; wiped)
# Lane env: S set, the wine env (sourced here), the census cache $S/census/cache (read only).
#   A. 01 lmap.py keys `$L` labels by the section's leaf (G06-1): 0x0074B2B0 before G06 (e4bc2eeaa3) v the G06 unit (579bff8807).
#      Unpatched: 0 label lines, and LEAFEQ with G06's static map line FAILS; patched: 10 lines and LEAFEQ PASS. Control: on the other
#      four G06 owners and the five G07 owners, the patched lines include every unpatched line.
#   B. 02 respell_batch predicts agree_std (G05-2): G05 replayed at 1a84ed39f7 (prep --auto, G05's staged sources, build). Unpatched:
#      0 predicted moves and 4 tracker mismatches; patched: the 4 agree_std moves and the tracker check matches. A private census cache
#      (hard links of the lane cache + census_b/) holds the four homes' entries for that commit's text.
#   C. 05 leafeq.py normalises ?A0x (S2_SUBDEF-2): 0x00857250's anonymous-namespace leaf compiled from two source paths (two hashes),
#      both leaves passed with a third, pinned hash. Unpatched FAIL, patched PASS; patched with the normalised `?A0x@` form PASS; a
#      different leaf FAILS; the anonymous leaf against its named twin (no `?A0x` scope) FAILS.
#   D. 05 apply_table.py matches table spellings up to the ?A0x hash: a delete written with another hash applies patched (misses 0) and
#      misses unpatched; an add of the same spelling with another hash is a duplicate patched; two table spellings that differ only by
#      hash at one target are ambiguous and still miss.
#   E. 03 lnk_gained.py (step 7 / 7b, S2_SUBDEF-4): S2_SUBDEF's own owner-link logs. The symbol-only comparison (`comm` of the symbol
#      sets) reads 0 gained; lnk_gained lists the definers gained on the existing GetSubDef clashes. Synthetic logs: a thin row's object
#      counts as its parent's; an excused symbol is not counted.
#   F. 04 strongdef_check.py, NODUPLICATES home v a new pick-any copy (S2_SUBDEF-4): S2_SUBDEF's four rows at BASE with its staged
#      sources. Unpatched: exit 0 and no GetSubDef line (the homes 0x008C3510 / 0x008F00F0 have no self_symbols line, so 6b never compared
#      them; the patch also reads each landed row's `// Leaf:` as its self when it has no graded line); patched: CLASH on GetSubDef<CMazeBattleDef> /
#      GetSubDef<CTavernGameCoinBaseDef>; patched with HOME_FIX_NEXT.txt (008c3510 008f00f0): NEXTFIX, exit 0, NEXTFIX_SYMBOLS.txt lists both.
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02f_test}; PARTS=${PARTS:-"A B C D E F"}
N=$(cd "$(dirname "$0")" && pwd); BASE=5731b4d424
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT S PYTHONDONTWRITEBYTECODE=1
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "worktree has changes under rebuild/ or tools/"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0
LT=tools/decomp_pipeline/linux_lane/lane_tools; KT=$LT/coordinator/kit; NB=$LT/naming_batch
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
at() { git checkout -q -- . 2>/dev/null; git clean -qfd -- tools rebuild/src >/dev/null 2>&1; git checkout -q --detach $1 || exit 2; }
patch_on() { for p in "$@"; do git apply $N/patches/$p || { echo "FAIL $p does not apply at $(git rev-parse --short HEAD)"; exit 1; }; done; }
patch_off() { git checkout -q -- tools; git clean -qfd -- tools >/dev/null 2>&1; }
cc() { local f=($(python3 - "$1" <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
    if kv.get('Address', '').lower() == sys.argv[1]: print(kv['Source'], *[f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')])
PY
)); mkdir -p $(dirname $2); python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/${f[0]} $2 "${f[@]:1}" >/dev/null 2>&1; [ -f $2 ]; }
trap 'cd "$WT"; git checkout -q -- . 2>/dev/null; git clean -qfd -- tools >/dev/null 2>&1; git checkout -q --detach '$BASE EXIT
has() { case " $PARTS " in *" $1 "*) return 0;; esac; return 1; }

if has A; then echo "== A. lmap.py section-leaf keys (patch 01)"
A=$OUT/A; mkdir -p $A/h $A/n
at e4bc2eeaa3; for a in 0074a100 0074a190 0074af50 0074b2b0 0074dbb0; do cc $a $A/h/$a.obj || { echo "FAIL compile $a (head)"; exit 1; }; done
at 579bff8807; for a in 0074a100 0074a190 0074af50 0074b2b0 0074dbb0; do cc $a $A/n/$a.obj || { echo "FAIL compile $a (G06)"; exit 1; }; done
at 7cfaffc426^; for a in 006b8640 00884e90 00884f60 00884f90 00884fe0; do cc $a $A/h/$a.obj || { echo "FAIL compile $a (head)"; exit 1; }; done
at 7cfaffc426; for a in 006b8640 00884e90 00884f60 00884f90 00884fe0; do cc $a $A/n/$a.obj || { echo "FAIL compile $a (G07)"; exit 1; }; done
at $BASE; C='?CreateCreatures@CTCCreatureGenerator@@IAEXPAVCThingCreatureBase@@@Z'
printf 'old\tnew\n?g_GeneratedCreatureCount@@3JA\t?RegionCreationCount@CTCCreatureGenerator@@1JA\n' > $A/map.tsv
for a in 0074a100 0074a190 0074af50 0074b2b0 0074dbb0 006b8640 00884e90 00884f60 00884f90 00884fe0; do python3 $KT/lmap.py $A/h/$a.obj $A/n/$a.obj > $A/$a.unpatched.tsv; done
(cat $A/map.tsv $A/0074b2b0.unpatched.tsv) > $A/m_un.tsv; python3 $KT/leafeq.py $A/h/0074b2b0.obj $A/n/0074b2b0.obj "$C" "$C" $A/m_un.tsv > $A/leafeq_unpatched.txt 2>&1
ck "A unpatched: lmap gives 0 label lines for 0x0074B2B0" "[ \$(grep -c . $A/0074b2b0.unpatched.tsv) = 0 ]"
ck "A unpatched: LEAFEQ 0x0074B2B0 FAILS on the renumbered labels" "tail -1 $A/leafeq_unpatched.txt | grep -q 'LEAFEQ FAIL'"
patch_on 01_lmap_section_leaf.patch
for a in 0074a100 0074a190 0074af50 0074b2b0 0074dbb0 006b8640 00884e90 00884f60 00884f90 00884fe0; do python3 $KT/lmap.py $A/h/$a.obj $A/n/$a.obj > $A/$a.patched.tsv; done
(cat $A/map.tsv $A/0074b2b0.patched.tsv) > $A/m_p.tsv; python3 $KT/leafeq.py $A/h/0074b2b0.obj $A/n/0074b2b0.obj "$C" "$C" $A/m_p.tsv > $A/leafeq_patched.txt 2>&1
ck "A patched: lmap gives 10 label lines for 0x0074B2B0" "[ \$(grep -c . $A/0074b2b0.patched.tsv) = 10 ]"
ck "A patched: LEAFEQ 0x0074B2B0 PASS with no pinned label line" "tail -1 $A/leafeq_patched.txt | grep -q 'LEAFEQ PASS'"
sup=1; for a in 0074a100 0074a190 0074af50 0074dbb0 006b8640 00884e90 00884f60 00884f90 00884fe0; do [ -z "$(comm -23 <(sort $A/$a.unpatched.tsv) <(sort $A/$a.patched.tsv))" ] || sup=0; done
ck "A control: on 9 other owner pairs the patched lines include every unpatched line" "[ $sup = 1 ]"
patch_off; fi

if has B; then echo "== B. respell_batch agree_std prediction (patch 02)"
B=$OUT/B; mkdir -p $B; K5=rebuild/candidates/manual/pending/2026-12-15_plan3/G05
# a private census cache: hard links of the lane cache (read only) plus census_b/, the four G05 homes' entries for their 1a84ed39f7 text
# (written once by $S/census/drv.py into a private copy; the lane cache has since dropped those text versions)
cp -al $S/census/cache $B/cache && cp $N/census_b/*.tsv $B/cache/ || { echo "FAIL private census cache"; exit 1; }
run_b() { at 1a84ed39f7; [ "$1" = patched ] && patch_on 02_respell_batch_agree_std.patch; rm -rf $B/$1
  python3 $NB/respell_batch.py prep $N/G05_kit.tsv $B/$1 --auto --cache $B/cache > $B/$1.prep.log 2>&1 || return 1
  (cd $K5/stage && find . -type f) | while read f; do cp $K5/stage/$f ${f#./}; done
  python3 $NB/respell_batch.py build $N/G05_kit.tsv $B/$1 --kit-id G05 --cache $B/cache > $B/$1.build.log 2>&1; local rc=$?; git checkout -q -- .; patch_off; return $rc; }
run_b unpatched; run_b patched; at $BASE; rm -rf $B/cache
ck "B unpatched: 0 predicted moves, 4 tracker mismatches" "tail -1 $B/unpatched.build.log | grep -q '0 predicted moves (tracker check: 4 mismatches'"
ck "B patched: 4 predicted moves, the tracker check matches" "tail -1 $B/patched.build.log | grep -q '4 predicted moves (tracker check: matches (4 moves))'"
ck "B patched: the 4 moves are split_unknown -> agree_std" "[ \$(grep -cP '\tsplit_unknown\tagree_std$' $B/patched/EXPECTED_MOVES.tsv) = 4 ]"
fi

if has C; then echo "== C. leafeq.py ?A0x normalisation (patch 05)"
C=$OUT/C; mkdir -p $C; at $BASE
src=$(python3 - <<'PY'
import re
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
    if kv.get('Address', '').lower() == '00857250': print(kv['Source'])
PY
)
cc 00857250 $C/a.obj || { echo "FAIL compile 00857250"; exit 1; }
cp rebuild/src/compiled/$src rebuild/src/compiled/$(dirname $src)/zz_tools02f_copy.cpp
python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$(dirname $src)/zz_tools02f_copy.cpp $C/b.obj > /dev/null 2>&1; rm -f rebuild/src/compiled/$(dirname $src)/zz_tools02f_copy.cpp
leafof() { python3 - $1 <<'PY'
import sys; sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
from objeq_rename import coff
s, y = coff(sys.argv[1]); print([x['name'] for x in y.values() if x['name'].startswith('??RCThingFilter_CombatCanCollideOrInteractWithThing@?A0x') and x['sec'] > 0][0])
PY
}
la=$(leafof $C/a.obj); lb=$(leafof $C/b.obj); pin=$(echo "$la" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x0badf00d/'); norm=$(echo "$la" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x/'); named=$(echo "$la" | sed -E 's/@\?A0x[0-9a-f]{8}@/@/')
ck "C setup: the two compiles hash the anonymous namespace differently" "[ '$la' != '$lb' ]"
lq() { python3 $KT/leafeq.py $C/a.obj $C/b.obj "$1" "$2" > $C/$3.txt 2>&1; tail -1 $C/$3.txt; }
r=$(lq "$pin" "$pin" unpatched_pinned); ck "C unpatched: the pinned leaf FAILS" "! echo '$r' | grep -q 'LEAFEQ PASS'"
patch_on 05_anon_hash_leafeq_tables.patch
r=$(lq "$pin" "$pin" patched_pinned); ck "C patched: the same leaf with differing hashes PASS" "echo '$r' | grep -q 'LEAFEQ PASS'"
r=$(lq "$norm" "$norm" patched_norm); ck "C patched: the normalised ?A0x@ form PASS" "echo '$r' | grep -q 'LEAFEQ PASS'"
r=$(lq "$pin" '?Kill@CThing@@QAEX_N@Z' patched_other); ck "C patched: a different leaf FAILS" "! echo '$r' | grep -q 'LEAFEQ PASS'"
r=$(lq "$pin" "$named" patched_named); ck "C patched: anonymous against named FAILS" "! echo '$r' | grep -q 'LEAFEQ PASS'"
patch_off; fi

if has D; then echo "== D. apply_table.py ?A0x matching (patch 05)"
D=$OUT/D; mkdir -p $D/r/rebuild/oracles; at $BASE
tab() { printf 'symbol\ttarget\twitness\n??RF@?A0x11111111@@QBE_NXZ\t00857250\t00857250\n?Twin@?A0x33333333@@YAXXZ\t00400000\t00400000\n?Twin@?A0x44444444@@YAXXZ\t00400000\t00400010\n' > $D/r/rebuild/oracles/reloc_bindings.tsv; }
printf 'action\tsymbol\ttarget\twitness\tnote\ndelete\t??RF@?A0x22222222@@QBE_NXZ\t00857250\t00857250\ttest\n' > $D/del.tsv
printf 'action\tsymbol\ttarget\twitness\tnote\nadd\t??RF@?A0x@@QBE_NXZ\t00857250\t00857260\ttest\n' > $D/add.tsv
printf 'action\tsymbol\ttarget\twitness\tnote\ndelete\t?Twin@?A0x55555555@@YAXXZ\t00400000\t00400000\ttest\n' > $D/amb.tsv
at_() { tab; FABLE_ROOT=$D/r python3 $NB/apply_table.py $1 > $2 2>&1; }
at_ $D/del.tsv $D/del_unpatched.log; ck "D unpatched: a delete with another hash misses" "grep -q 'misses 1' $D/del_unpatched.log"
patch_on 05_anon_hash_leafeq_tables.patch
at_ $D/del.tsv $D/del_patched.log; ck "D patched: the delete applies (misses 0) and the line is gone" "grep -q 'misses 0' $D/del_patched.log && ! grep -q '??RF@' $D/r/rebuild/oracles/reloc_bindings.tsv"
at_ $D/add.tsv $D/add_patched.log; ck "D patched: an add of the normalised spelling is a duplicate" "grep -q 'misses 1' $D/add_patched.log && grep -q 'dup add' $D/add_patched.log"
at_ $D/amb.tsv $D/amb_patched.log; ck "D patched: two table spellings that differ by hash alone stay ambiguous (miss)" "grep -q 'misses 1' $D/amb_patched.log"
patch_off; fi

if has E; then echo "== E. lnk_gained.py, definers gained on an existing clash (patch 03)"
E=$OUT/E; mkdir -p $E; at $BASE; SL=rebuild/candidates/manual/pending/2026-12-15_plan3/S2_SUBDEF/logs
sy() { grep -oP 'LNK2005: .*\(\K[^()\s]+(?=\) already defined)' $1 | sort -u; }
ck "E unpatched: the symbol-only comparison reads 0 gained on S2_SUBDEF's owner link" "[ \$(comm -23 <(sy $SL/LINK_owners_new_lnk2005.log) <(sy $SL/LINK_owners_head_lnk2005.log) | grep -c .) = 0 ]"
patch_on 03_land_check_definers_gained_anon.patch
python3 $KT/lnk_gained.py $SL/LINK_owners_new_lnk2005.log $SL/LINK_owners_head_lnk2005.log > $E/subdef.txt
ck "E patched: lnk_gained lists the definers gained on S2_SUBDEF's GetSubDef clashes" "grep -q 'GetSubDef@VCMazeBattleDef' $E/subdef.txt && grep -qP '\\t\\+' $E/subdef.txt"
printf 'b.obj : error LNK2005: "x" (?S@@3HA) already defined in a.obj\n' > $E/h.log
printf 'b.obj : error LNK2005: "x" (?S@@3HA) already defined in a.obj\nc.obj : error LNK2005: "x" (?S@@3HA) already defined in a.obj\nt.obj : error LNK2005: "y" (?T@@3HA) already defined in p.obj\n' > $E/n.log
printf 'p.obj : error LNK2005: "y" (?T@@3HA) already defined in q.obj\n' >> $E/h.log
printf 'thin\tparent\nt\tq\n' > $E/os.tsv; printf '?S@@3HA\n' > $E/ex.txt
python3 $KT/lnk_gained.py $E/n.log $E/h.log $E/os.tsv > $E/syn.txt 2>/dev/null
ck "E patched: a definer added to an existing clash is gained; a thin row's object counts as its parent's" "[ \"\$(cat $E/syn.txt)\" = \"\$(printf '?S@@3HA\t+c')\" ]"
python3 $KT/lnk_gained.py $E/n.log $E/h.log $E/os.tsv $E/ex.txt > $E/syn_ex.txt 2>$E/syn_ex.err
ck "E patched: an excused symbol is not counted (and is reported on stderr)" "[ ! -s $E/syn_ex.txt ] && grep -q '^excused' $E/syn_ex.err"
ck "E patched: land_check.sh parses" "bash -n $KT/land_check.sh"
patch_off; fi

if has F; then echo "== F. strongdef_check.py, NODUPLICATES home v a new pick-any copy (patch 04)"
F=$OUT/F; at $BASE; SK=rebuild/candidates/manual/pending/2026-12-15_plan3/S2_SUBDEF
while IFS=$'\t' read -r p sha n loc kind old; do [ "$p" = staged_path ] && continue; [ "$(sha1sum $p | cut -c1-40)" = "$old" ] || { echo "FAIL S2_SUBDEF base text changed: $p"; exit 1; }; cp $SK/stage/$p $p; done < $SK/FILES.tsv
rows=$(cat $SK/rows.txt | tr '\n' ' ')
for o in unpatched patched nextfix; do mkdir -p $F/$o; for a in $rows; do cc $a $F/$o/lv/${a:0:2}/${a:2:2}/$a/$a.obj || { echo "FAIL compile $a"; exit 1; }; done; done
rm -rf $F/kit; cp -a $SK $F/kit; rm -rf $F/kit/stage $F/kit/logs; rm -f $F/kit/HOME_FIX_NEXT.txt
CENSUS_CACHE=$S/census/cache python3 $KT/strongdef_check.py $F/kit $F/unpatched $rows > $F/unpatched.log 2>&1; rcu=$?
ck "F unpatched: exit 0 and no GetSubDef line: the homes have no self_symbols line, so 6b never sees their copies" "[ $rcu = 0 ] && ! grep -q 'GetSubDef' $F/unpatched/STRONGDEF.txt"
git checkout -q -- rebuild; patch_on 04_strongdef_noduplicates_home.patch
while IFS=$'\t' read -r p sha n loc kind old; do [ "$p" = staged_path ] && continue; cp $SK/stage/$p $p; done < $SK/FILES.tsv
CENSUS_CACHE=$S/census/cache python3 $KT/strongdef_check.py $F/kit $F/patched $rows > $F/patched.log 2>&1; rcp=$?
ck "F patched: CLASH on the GetSubDef<CMazeBattleDef> and <CTavernGameCoinBaseDef> copies" "[ $rcp = 1 ] && grep -qP '^CLASH\t.*GetSubDef@VCMazeBattleDef.*NODUPLICATES' $F/patched/STRONGDEF.txt && grep -qP '^CLASH\t.*GetSubDef@VCTavernGameCoinBaseDef' $F/patched/STRONGDEF.txt"
printf '008c3510\n008f00f0\n' > $F/kit/HOME_FIX_NEXT.txt
CENSUS_CACHE=$S/census/cache python3 $KT/strongdef_check.py $F/kit $F/nextfix $rows > $F/nextfix.log 2>&1; rcn=$?
ck "F patched + HOME_FIX_NEXT.txt: exit 0, NEXTFIX lines, both symbols in NEXTFIX_SYMBOLS.txt" "[ $rcn = 0 ] && grep -q '^NEXTFIX' $F/nextfix/STRONGDEF.txt && [ \$(grep -c 'GetSubDef' $F/nextfix/NEXTFIX_SYMBOLS.txt) = 2 ]"
git checkout -q -- rebuild; patch_off; fi

at $BASE
echo "failures: $fails"
[ $fails = 0 ] && echo TEST_TOOLS02F_OK
