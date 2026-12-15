#!/bin/bash
# test_tools01.sh [PATCHED_TOOLS_ROOT] : every tools01 gate on today's landed kits (must pass) and on a planted negative (must fail).
# Run from the repo root of a checkout at or after BASE, lane env sourced (S set). PATCHED_TOOLS_ROOT is a tools/ tree with the
# patches applied (default: apply them to a mirror under $S/tools01_mirror: symlinks to this checkout's tools/, patched files copied).
# Prints TEST_TOOLS01_OK. The census cache ($S/census/cache) feeds test_a34.py part 3.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")" && pwd); R=$(git -C "$N" rev-parse --show-toplevel); cd "$R"; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R
T=$S/tools01_test; rm -rf $T; mkdir -p $T; fails=0
pass() { echo "PASS $*"; }; fail() { echo "FAIL $*"; fails=$((fails+1)); }
LT=tools/decomp_pipeline/linux_lane/lane_tools; CO=$LT/coordinator
# the patched tree
M=${1:-$S/tools01_mirror}
if [ $# -eq 0 ]; then rm -rf $M; mkdir -p $M/tools; cp -as $R/tools/. $M/tools/ 2>/dev/null
  for f in decomp_pipeline/reloc_identity.py decomp_pipeline/verify_and_land.py decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py decomp_pipeline/linux_lane/lane_tools/coordinator/land_check.py; do rm -f $M/tools/$f; cp $R/tools/$f $M/tools/$f; done
  for p in $N/patches/*.patch; do patch -s -p1 -d $M < $p || { echo "patch $p does not apply"; exit 1; }; done
  for f in shared_gates.py objeq_rename.py LINKORDER_BASELINE.tsv; do rm -f $M/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/$f; cp $N/$f $M/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/$f; done; fi
MC=$M/tools/decomp_pipeline/linux_lane/lane_tools/coordinator; G=$MC/shared_gates.py
# compile helper (catalog flags)
cc() { local a=$1 out=$2; local line=$(python3 - $a <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); m = re.search(r"Address = '%s'(.*?)\n    \}" % sys.argv[1], ps, re.S)
src = re.search(r"Source = '([^']+)'", m.group(1)).group(1); fl = re.search(r"CompilerFlags = '([^']*)'", m.group(1))
print(src, ' '.join(f for f in (fl.group(1).split() if fl else []) if f not in ('/O2', '/Oy', '/W3')), sep='\t')
PY
); python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$(echo "$line" | cut -f1) $out $(echo "$line" | cut -f2) > $out.log 2>&1; }
# 1. A3.4 lander (record_bindings / second_target / funclet pairs): a static-data witness (0x007AAC50 defines a storage-class-3
#    datum) and four EH funclet rows, compiled here with their catalog flags
cc 007aac50 $T/007aac50.obj || fail "compile 007aac50"; : > $T/funclet_objs.tsv
for a in 01210df0 01210eb9 01210ed1 012114f4; do cc $a $T/$a.obj && printf '%s\t-\t%s\n' $a $T/$a.obj >> $T/funclet_objs.tsv || fail "compile $a"; done
A34_STATIC_OBJ=$T/007aac50.obj A34_FUNCLET_OBJS=$T/funclet_objs.tsv python3 $N/test_a34.py $M/tools/decomp_pipeline $S/census/cache > $T/a34.txt 2>&1 && pass "A3.4 lander: $(grep -c '^OK' $T/a34.txt) checks, $(grep -c '^OK   2 static' $T/a34.txt) static, $(grep -c '^OK   4 funclet pairs' $T/a34.txt) funclet rows ($(grep 'census pairs' $T/a34.txt | sed 's/^ *//'))" || { cat $T/a34.txt; fail "A3.4"; }
# 2. PK_DEBT with comdat_cmp (g45: 0x0065A5BB's HasTC copy v the landed emitter 0x0065A41C)
SYM='?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z'; for a in 0065a5bb 0065a41c 004118c0; do cc $a $T/$a.obj || fail "compile $a"; done
P=rebuild/candidates/manual/pending/2026-12-14_pass33_rows/g45; T3=rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv
python3 $G pkdebt $P/PK_DEBT.tsv 0065a5bb "$SYM" $T/0065a5bb.obj $T $T3 > $T/pk1.txt && pass "PK_DEBT g45: $(cat $T/pk1.txt)" || fail "PK_DEBT g45 $(cat $T/pk1.txt)"
printf 'address\tsymbol\temitter\n0065a5bb\t%s\t004118c0\n' "$SYM" > $T/PK_DEBT_neg.tsv
python3 $G pkdebt $T/PK_DEBT_neg.tsv 0065a5bb "$SYM" $T/0065a5bb.obj $T $T3 > $T/pk2.txt && fail "PK_DEBT negative (emitter 0x004118C0) passed" || pass "PK_DEBT negative: $(cat $T/pk2.txt | cut -c1-160)"
head -1 $T3 > $T/t3_empty.tsv; mkdir -p $T/pkd_only; cp $P/PK_DEBT.tsv $T/pkd_only/   # without the kit's T3_ADD.tsv
python3 $G pkdebt $T/pkd_only/PK_DEBT.tsv 0065a5bb "$SYM" $T/0065a5bb.obj $T $T/t3_empty.tsv > $T/pk3.txt && fail "PK_DEBT negative (no T3 booking) passed" || pass "PK_DEBT negative (no T3 booking): $(cut -c1-140 $T/pk3.txt)"
# 2b. the land_check.py hook: pk_debt_ok on a run dir holding g45's PK_DEBT.tsv (the emitter is compiled by the hook)
mkdir -p $T/run $T/hw; cp $P/PK_DEBT.tsv $T/run/; printf 'address\tverdict\told\tnew\n' > $T/run/RESULTS.tsv
(cd $R && python3 - $MC $T <<'PY') > $T/hook.txt 2>&1 && pass "land_check.py pk_debt_ok: $(tail -1 $T/hook.txt)" || { cat $T/hook.txt; fail "land_check.py pk_debt_ok"; }
import sys, importlib.util
mc, t = sys.argv[1:3]; spec = importlib.util.spec_from_file_location('lc', mc + '/land_check.py'); lc = importlib.util.module_from_spec(spec); spec.loader.exec_module(lc)
lc.C = mc   # the patched coordinator dir (shared_gates.py beside it)
sym = '?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z'
ok = lc.pk_debt_ok(t + '/run', '0065a5bb', sym, t + '/0065a5bb.obj', t + '/hw')
open(t + '/run/PK_DEBT.tsv', 'w').write('address\tsymbol\temitter\n0065a5bb\t%s\t004118c0\n' % sym)
bad = lc.pk_debt_ok(t + '/run', '0065a5bb', sym, t + '/0065a5bb.obj', t + '/hw2')
print('g45 copy booked', ok, '; wrong emitter booked', bad); sys.exit(0 if ok and not bad else 1)
PY
# 3. link order (catalog order; today's pairs are the baseline)
python3 $G linkorder $T3 - --baseline $MC/LINKORDER_BASELINE.tsv > $T/lo1.txt && pass "link order today: $(head -1 $T/lo1.txt)" || { cat $T/lo1.txt; fail "link order today"; }
(head -1 $T3; grep -P '\t0x00B439C0\t' $T3 | sed 's/emitted by 3 row(s): /emitted by 4 row(s): 00401011 /') > $T/t3_neg.tsv
python3 $G linkorder $T/t3_neg.tsv - --baseline $MC/LINKORDER_BASELINE.tsv > $T/lo2.txt && fail "link order negative passed" || pass "link order negative: $(grep BAD $T/lo2.txt)"
# 4. vtgate2 stop rule (A4.1): selftest, and g44's 0x00447A40 reads GATE2 OK without VT_ACCEPT
python3 $MC/vtgate2.py --selftest > $T/vt_self.txt 2>&1 && pass "vtgate2 selftest: $(grep -c ' OK ' $T/vt_self.txt) controls" || { cat $T/vt_self.txt; fail "vtgate2 selftest"; }
cc 00447a40 $T/00447a40.obj && v=$(python3 $MC/vtgate2.py $T/00447a40.obj 2>&1 | tail -1); [ "$v" = "GATE2 OK" ] && pass "vtgate2 g44 0x00447A40: $v (HEAD vtgate2: $(python3 $CO/vtgate2.py $T/00447a40.obj 2>&1 | tail -1))" || fail "vtgate2 g44: $v"
# 5. compare under a new name (A4.3): the t04 swap, HEAD object v the respelt row, with and without the map
K=rebuild/candidates/manual/pending/2026-12-15_advisor_work/t04
if [ -d $K ]; then F=$(awk -F'\t' 'NR>1 && $1 ~ /src\/compiled/{print $1; exit}' $K/FILES.tsv)
  # the row as it was when the kit was committed (before t04 landed), compiled with the row's catalog flags (none)
  KC=$(git log --format=%H --diff-filter=A -1 -- $K/FILES.tsv); git show $KC:$F > $T/head_a66c20.cpp || fail "pre-landing text of $F"
  python3 -I $LT/c32x/fx/cc.py $T/head_a66c20.cpp $T/head_a66c20.obj > $T/head_a66c20.log 2>&1 || fail "compile the pre-landing row"
  python3 -I $LT/c32x/fx/cc.py $K/stage/$F $T/new_a66c20.obj > $T/new_a66c20.log 2>&1 || fail "compile the t04 staged row"
  python3 $MC/objeq_rename.py $T/head_a66c20.obj $T/new_a66c20.obj $K/RENAME.tsv > $T/rn1.txt && pass "objeq_rename t04 with the swap map: $(tail -1 $T/rn1.txt)" || { cat $T/rn1.txt; fail "objeq_rename t04"; }
  python3 $MC/objeq_rename.py $T/head_a66c20.obj $T/new_a66c20.obj > $T/rn2.txt && fail "objeq_rename t04 without a map passed" || pass "objeq_rename negative (no map): $(tail -1 $T/rn2.txt)"; fi
[ -z "$(git status --porcelain -- rebuild/src)" ] || fail "rebuild/src left dirty"
[ $fails = 0 ] && echo TEST_TOOLS01_OK || { echo "TEST_TOOLS01_FAIL $fails"; exit 1; }
