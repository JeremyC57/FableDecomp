#!/bin/bash
# test_tools02.sh WT [PARTS] : every tools02 tool on landed kits (must pass) and on planted negatives (must fail). Prints TEST_TOOLS02_OK.
#   WT     a git worktree of this repository that the test may check out and reset (never the shared checkout: the test runs kits there).
#   PARTS  any of g1 g1neg sd lf g2 g6 ns (default: all). Lane env: S set; the census cache $S/census/cache feeds g2 / g6.
# G1 replays each kit at its landing commit's parent with the tools02 files overlaid on the worktree (tools/ untracked copies) and the kit's
# land_check.sh replaced by the two-line stub, then compares the gate lines with the kit's committed logs/land_check.log.
set -u -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); shift; PARTS=${*:-g1 g1neg sd lf g2 g6 ns}
N=$(cd "$(dirname "$0")" && pwd); R=${REPO:-$(git -C "$N" rev-parse --show-toplevel)}   # REPO: the checkout that holds the kits (default: the one holding this folder)
[ "$WT" != "$R" ] || { echo "WT must not be the checkout that holds this kit"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT
T=$S/names3/tools02_test; mkdir -p $T; fails=0; pass() { echo "PASS $*"; }; fail() { echo "FAIL $*"; fails=$((fails+1)); }
ADV=rebuild/candidates/manual/pending/2026-12-15_advisor_work; CO=tools/decomp_pipeline/linux_lane/lane_tools/coordinator
NEW=$N/new
reset_wt() { git -C $WT reset -q --hard; git -C $WT clean -fdq -- rebuild ghidra_out tools docs; }
overlay() {   # the tools02 files on the worktree (and coordinator/objeq_rename.py where the commit predates tools01)
  cp -r $NEW/tools/. $WT/tools/; [ -f $WT/$CO/objeq_rename.py ] || cp $R/$CO/objeq_rename.py $WT/$CO/objeq_rename.py; }
at() { reset_wt; git -C $WT checkout -q --detach "$1" || return 1; overlay; }
gate_lines() { grep -E '^(regrade|rename equality|leaf equality|owner link|link:|vtgate2:|pk_all|# residual|moves )|_GATES_PASS$' "$1" | sed -E 's/^(owner link|link): .*(LNK2005 symbols gained [0-9]+|new LNK2005 symbols [0-9]+|new [0-9]+)$/\1: \2/; s/(new LNK2005 symbols|LNK2005 symbols gained|new) ([0-9]+)$/gained \2/; s/^(ADV|KIT)_/GATE_/'; }
replay() {   # replay KIT LANDING [MUTATOR]: the kit at LANDING^ under the stub; prints the run log path
  local k=$1 c=$2 mut=${3:-}; at $c^ || { echo "checkout $c^ failed"; return 1; }
  cp $NEW/$CO/kit/land_check.stub.sh $WT/$ADV/$k/land_check.sh
  [ -n "$mut" ] && (cd $WT && $mut $ADV/$k)
  local out=$S/names3/run_t02_$k; ( cd $WT && time bash $ADV/$k/land_check.sh $out ) > $T/$k${mut:+_$mut}.log 2>&1; local rc=$?
  find $out -name '*.obj' -delete 2>/dev/null; rm -rf $out/lv; return $rc; }
# ------------------------------------------------------------------ G1 positives
if [[ " $PARTS " == *" g1 "* ]]; then
  for kc in ${G1KITS:-n12:71d8be0a09 n07:ef5053efba n03:f069365685 n11:88ef04724c n10:19842bb386 n06:a8d908992b r20:2479e4f671}; do k=${kc%%:*}; c=${kc##*:}
    replay $k $c; rc=$?
    diff <(gate_lines $R/$ADV/$k/logs/land_check.log) <(gate_lines $T/$k.log) > $T/$k.diff
    if [ $rc = 0 ] && [ ! -s $T/$k.diff ] && grep -q '^\[step 7' $T/$k.log && grep -q '^steps (s): ' $T/$k.log; then
      pass "G1 $k at $c^: gates as committed ($(gate_lines $T/$k.log | grep -c .) lines), $(grep '^steps (s)' $T/$k.log | grep -o 'total=[0-9]*')s, $(grep -c '^\[step ' $T/$k.log) step marks"
    else tail -5 $T/$k.log; cat $T/$k.diff; fail "G1 $k (rc $rc)"; fi
  done
  # stale $L labels (n10): the kit's three `$L` lines renumbered by +7 still pass, because 7c regenerates the map
  stale_l() { python3 - $1/RENAME.tsv <<'PY'
import sys, re
p = sys.argv[1]; t = open(p).read(); t2 = re.sub(r'\$L(\d+)', lambda m: '$L%d' % (int(m.group(1)) + 7), t); assert t2 != t; open(p, 'w').write(t2)
PY
  }
  replay n10 19842bb386 stale_l; rc=$?
  [ $rc = 0 ] && grep -q 'kit 3, regenerated 3' $T/n10_stale_l.log && pass "G1 n10 with stale \$L lines: passes, map regenerated ($(grep -o 'kit 3, regenerated 3' $T/n10_stale_l.log))" || { tail -5 $T/n10_stale_l.log; fail "G1 n10 stale \$L"; }
fi
# ------------------------------------------------------------------ G1 negatives
if [[ " $PARTS " == *" g1neg "* ]]; then
  # n13 (held: six HDR_AS_HEAD rows add a row-local subclass model where engine/C<Sub>BankStateBlock.h exists) must stop at step 1e
  at origin/FullDecomp || at HEAD; cp $NEW/$CO/kit/land_check.stub.sh $WT/$ADV/n13/land_check.sh
  ( cd $WT && bash $ADV/n13/land_check.sh $S/names3/run_t02_n13 ) > $T/n13.log 2>&1 && fail "G1 n13 passed" || {
    grep -q 'gains SHARED_HEADER_AVAILABLE C.*BankStateBlock' $T/n13.log && grep -q 'CHAIN_STOP header policy' $T/n13.log && pass "G1 n13 stops at 1e: $(grep -c 'gains SHARED_HEADER_AVAILABLE' $T/n13.log) gained warnings ($(grep -m1 'gains' $T/n13.log | sed 's/.*gains //'))" || { tail -5 $T/n13.log; fail "G1 n13 stopped elsewhere"; }; }
  rm -rf $S/names3/run_t02_n13
  # a new row listed in HDR_AS_HEAD stops at 0e (r20's first NEW_ROWS.tsv row planted into HDR_AS_HEAD.txt)
  hah_new() { awk -F'\t' 'NR==2{print $1}' $1/NEW_ROWS.tsv >> $1/HDR_AS_HEAD.txt; }
  replay r20 2479e4f671 hah_new && fail "G1 new row in HDR_AS_HEAD passed" || { grep -q 'new rows listed in HDR_AS_HEAD.txt' $T/r20_hah_new.log && pass "G1 new row in HDR_AS_HEAD stops at 0e ($(grep -o 'HDR_AS_HEAD.txt.*' $T/r20_hah_new.log | head -1 | cut -c1-120))" || { tail -3 $T/r20_hah_new.log; fail "G1 HDR_AS_HEAD new row stopped elsewhere"; }; }
  # a planted extra function in an owner (n07 0x00C60AF0): bytes MATCH, but the object differs, so 7c stops
  plant_fn() { python3 - $1 <<'PY'
import sys, csv, hashlib, os
k = sys.argv[1]; rows = list(csv.reader(open(k + '/FILES.tsv'), delimiter='\t'))
for r in rows:
    if r[0].endswith('_00c60af0.cpp'):
        p = k + '/stage/' + r[0]; t = open(p, newline='').read() + '\nint tools02_planted_function() { return 7; }\n'; open(p, 'w', newline='').write(t)
        r[1] = hashlib.sha1(t.encode()).hexdigest()
open(k + '/FILES.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in rows))
PY
  }
  replay n07 ef5053efba plant_fn && fail "G1 planted function passed" || { grep -q 'CHAIN_STOP objeq_rename 00c60af0' $T/n07_plant_fn.log && pass "G1 planted function stops at 7c ($(grep -m1 -i 'fail' $T/n07_plant_fn.log | cut -c1-90))" || { tail -4 $T/n07_plant_fn.log; fail "G1 planted function stopped elsewhere"; }; }
  # a planted strong datum in two LEAFEQ owners (n03 0x006A0C90 / 0x006A0CC0; 7c skips them): the owner link gains an LNK2005 (7b)
  plant_dup() { python3 - $1 <<'PY'
import sys, csv, hashlib
k = sys.argv[1]; rows = list(csv.reader(open(k + '/FILES.tsv'), delimiter='\t'))
for r in rows:
    if r[0].endswith(('_006a0c90.cpp', '_006a0cc0.cpp')):
        p = k + '/stage/' + r[0]; t = open(p, newline='').read() + '\nint tools02_planted_datum = 1;\n'; open(p, 'w', newline='').write(t)
        r[1] = hashlib.sha1(t.encode()).hexdigest()
open(k + '/FILES.tsv', 'w').write(''.join('\t'.join(r) + '\n' for r in rows))
PY
  }
  replay n03 f069365685 plant_dup && fail "G1 planted LNK2005 passed" || { grep -q 'CHAIN_STOP owner ports gain LNK2005' $T/n03_plant_dup.log && grep -q 'tools02_planted_datum' $T/n03_plant_dup.log && pass "G1 planted LNK2005 stops at 7b (full link.log symbol sets)" || { tail -4 $T/n03_plant_dup.log; fail "G1 planted LNK2005 stopped elsewhere"; }; }
  # the size guard (step 10) with its limit lowered to 1 KB on n12 (a passing kit): it must stop on the run's own logs
  at 71d8be0a09^; cp $NEW/$CO/kit/land_check.stub.sh $WT/$ADV/n12/land_check.sh
  ( cd $WT && KIT_LOG_LIMIT_KB=0 bash $ADV/n12/land_check.sh $S/names3/run_t02_n12s ) > $T/n12_size.log 2>&1 && fail "G1 size guard passed" || { grep -q 'CHAIN_STOP run files over 0 KB' $T/n12_size.log && pass "G1 size guard stops at step 10 with the limit at 0 KB ($(grep -o 'over 0 KB.*' $T/n12_size.log | wc -w) words of file list)" || { tail -3 $T/n12_size.log; fail "G1 size guard"; }; }
  rm -rf $S/names3/run_t02_n12s
fi
if [[ " $PARTS " == *" sd "* ]]; then
  # step 6b (strongdef_check.py), direct: 0x006A0CC0's object, and the same source with a planted out-of-line definition of 0x00557840's self
  # (?ResetButtonCounts@@YAXXZ). In a whole kit run pk_all (step 5) already stops such a body at its table address; 6b also names the owner.
  at origin/FullDecomp; U=$T/sd_unit; rm -rf $U; mkdir -p $U/kit $U/out/lv/00/6a/006a0cc0; : > $U/kit/FILES.tsv
  src=$(cd $WT && git ls-files 'rebuild/src/compiled/*_006a0cc0.cpp'); fl=$(cd $WT && python3 -c "
import re; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); m=re.search(r\"Address = '006a0cc0'(.*?)\\n    \\}\", ps, re.S)
f=re.search(r\"CompilerFlags = '([^']*)'\", m.group(1)); print(' '.join(x for x in (f.group(1).split() if f else []) if x not in ('/O2','/Oy','/W3')))")
  (cd $WT && python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $src $U/out/lv/00/6a/006a0cc0/006a0cc0.obj $fl > /dev/null 2>&1)
  (cd $WT && python3 $CO/kit/strongdef_check.py $U/kit $U/out 006a0cc0) > $T/sd_pos.txt 2>&1 && pass "G1 6b direct, clean object: $(tail -1 $T/sd_pos.txt | cut -c1-110)" || { cat $T/sd_pos.txt; fail "G1 6b clean object"; }
  echo 'void ResetButtonCounts() { }' >> $WT/$src
  (cd $WT && python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $src $U/out/lv/00/6a/006a0cc0/006a0cc0.obj $fl > /dev/null 2>&1); (cd $WT && git checkout -q -- $src)
  (cd $WT && python3 $CO/kit/strongdef_check.py $U/kit $U/out 006a0cc0) > $T/sd_neg.txt 2>&1 && fail "G1 6b planted definition passed" || { grep -q '0x00557840' $T/sd_neg.txt && pass "G1 6b direct, planted definition: $(grep -m1 '0x00557840' $T/sd_neg.txt | cut -c1-120)" || { cat $T/sd_neg.txt; fail "G1 6b planted"; }; }
  rm -rf $U
fi
# ------------------------------------------------------------------ land_followon fork check
if [[ " $PARTS " == *" lf "* ]]; then
  reset_wt; git -C $WT checkout -q --detach origin/FullDecomp; overlay
  # tools02b: after the coordinator applied tools02, origin already carries patch 01 (reverse-applies cleanly): use it as it is
  if (cd $WT && git apply -p1 --reverse --check $N/patches/01_land_followon_kit_gate.patch 2>/dev/null); then echo "note: patch 01 is already applied at origin/FullDecomp"
  else (cd $WT && git apply -p1 $N/patches/01_land_followon_kit_gate.patch) || fail "patch 01 does not apply"; fi
  chk=$(sed -n '/^KG=\$C\/..\/kit/,/exit 1; fi$/p' $WT/$CO/c32/land_followon.sh)
  fork() { local N=$1 C=$WT/$CO/c32; eval "$chk"; return 0; }
  mkdir -p $T/lf/stub $T/lf/copy $T/lf/legacy $T/lf/fork
  cp $NEW/$CO/kit/land_check.stub.sh $T/lf/stub/land_check.sh; cp $NEW/$CO/kit/land_check.sh $T/lf/copy/land_check.sh
  cp $R/$ADV/n12/land_check.sh $T/lf/legacy/land_check.sh; (cat $R/$ADV/n12/land_check.sh; echo '# an unreviewed exception') > $T/lf/fork/land_check.sh
  for k in stub copy legacy; do ( fork $T/lf/$k ) > $T/lf_$k.txt 2>&1 && pass "land_followon accepts the $k land_check.sh" || fail "land_followon refused the $k land_check.sh: $(cat $T/lf_$k.txt)"; done
  ( fork $T/lf/fork ) > $T/lf_fork.txt 2>&1 && fail "land_followon accepted a new fork" || pass "land_followon stops a new fork: $(cut -c1-80 $T/lf_fork.txt)"
  ( ALLOW_KIT_FORK=1 fork $T/lf/fork ) > /dev/null 2>&1 && pass "ALLOW_KIT_FORK=1 lets the coordinator through" || fail "ALLOW_KIT_FORK"
  # tools02b: the stub kits and byte copies of the shared gate (a kit gated before tools02, this folder's own new/ copy) are not forks
  n=$(cd $R && find rebuild/candidates/manual/pending -name land_check.sh | while read f; do cmp -s $f $NEW/$CO/kit/land_check.stub.sh || cmp -s $f $NEW/$CO/kit/land_check.sh \
      || grep -qP "^$(sha1sum $f | cut -c1-40)\t" $NEW/$CO/kit/LEGACY_FORKS.txt || echo $f; done | grep -c .)
  ns_=$(cd $R && find rebuild/candidates/manual/pending -name land_check.sh | while read f; do cmp -s $f $NEW/$CO/kit/land_check.stub.sh && echo $f; done | grep -c .)
  [ "$n" = 0 ] && pass "every kit land_check.sh in this checkout is the stub ($ns_), a copy of the shared gate, or a listed legacy fork ($(cd $R && find rebuild/candidates/manual/pending -name land_check.sh | wc -l) files)" || fail "$n kit land_check.sh files are neither the stub, a gate copy, nor in LEGACY_FORKS.txt"
fi
# ------------------------------------------------------------------ G2 / G6 (parts appended below)
G2G6_HOOK=1
. $N/test_g2g6.sh
reset_wt
[ $fails = 0 ] && echo TEST_TOOLS02_OK || { echo "TEST_TOOLS02_FAIL $fails"; exit 1; }
