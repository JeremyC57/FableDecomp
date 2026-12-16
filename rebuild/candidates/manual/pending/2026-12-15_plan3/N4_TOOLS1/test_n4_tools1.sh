#!/bin/bash
# test_n4_tools1.sh WT [OUT] : N4_TOOLS1's test. WT is a clean worktree at the origin tip with this kit folder in it. The patches are applied
# to WT, tested, and reversed (WT is left as it was). Prints PASS / FAIL per check; the last line is N4_TOOLS1_TEST_PASS or _FAIL.
set -u
WT=$(cd "$1" && pwd); OUT=${2:-$S/tools1/n4_tools1_test}; KD=$(cd "$(dirname "$0")" && pwd)
rm -rf "$OUT"; mkdir -p "$OUT"; cd "$WT"; echo "FABLE_ROOT=${FABLE_ROOT:-unset} WT=$WT"
export FABLE_ROOT=$WT W=$WT
LT=tools/decomp_pipeline/linux_lane/lane_tools; fails=0
ok() { echo "PASS $1"; }; bad() { echo "FAIL $1"; fails=$((fails + 1)); }
git apply --check "$KD"/patches/*.patch || { echo "patches do not apply"; echo N4_TOOLS1_TEST_FAIL; exit 1; }
mkdir -p "$OUT/orig"; cp $LT/coordinator/kit/lnk_gained.py $LT/coordinator/kit/land_check.sh "$OUT/orig/"
git apply "$KD"/patches/*.patch; trap 'cd "$WT"; git apply -R "$KD"/patches/*.patch' EXIT
: > "$OUT/empty.log"; FX="$KD/fixtures/lib_atexit_link.log"
# 1. a row-v-library clash with a C symbol (N3 S1_01 run 3: 0x004012BC _atexit v LIBC.lib(onexit.obj)) is gained; the old parser read 0
[ "$(python3 $LT/coordinator/kit/lnk_gained.py "$FX" "$OUT/empty.log")" = "_atexit" ] && ok "lnk_gained reads the library clash" || bad "lnk_gained library clash"
[ -z "$(python3 "$OUT/orig/lnk_gained.py" "$FX" "$OUT/empty.log")" ] && ok "control: the old parser read nothing" || bad "control (old parser)"
[ -z "$(python3 $LT/coordinator/kit/lnk_gained.py "$FX" "$FX")" ] && ok "the same clash on both sides is not gained" || bad "same clash both sides"
# 2. gate sy(): the patched grep reads the C symbol; the old one did not
eval "$(grep '^sy()' $LT/coordinator/kit/land_check.sh)"; [ "$(sy "$FX")" = "_atexit" ] && ok "land_check sy() reads _atexit" || bad "sy() C symbol"
# 3. regression: every committed new/head LNK2005 log pair reads the same under both parsers (C++ lines), and sy() is unchanged on them
#    pairs: every committed owner-link pair (LINK_owners_new / _head) and step-7 pair (LINK_with / LINK_head), pending and landed batches
n=0; d=0; for nl in $( (find rebuild/candidates/manual -name '*_new_lnk2005.log' -size +0; find rebuild/candidates/manual -name 'LINK_with_lnk2005.log' -size +0) | sort); do hl=${nl/_new_/_head_}; hl=${hl/LINK_with_/LINK_head_}; [ -f "$hl" ] || continue; n=$((n + 1))
  [ "$(python3 "$OUT/orig/lnk_gained.py" "$nl" "$hl" 2>&1)" = "$(python3 $LT/coordinator/kit/lnk_gained.py "$nl" "$hl" 2>&1)" ] || { d=$((d + 1)); echo "  differs: $nl"; }
  [ "$(grep -oP 'LNK2005: .*\(\K[^()\s]+(?=\) already defined)' "$nl" | sort -u)" = "$(sy "$nl")" ] || { d=$((d + 1)); echo "  sy differs: $nl"; }; done
[ $n -gt 0 ] && [ $d -eq 0 ] && ok "regression: $n committed log pairs read the same" || bad "regression ($d of $n differ)"
# 3b. the committed LNK2005 logs the patch concerns: lines naming a library definer or a C symbol (the old parser skipped them)
c=0; for f in $(find rebuild/candidates/manual -name '*lnk2005*.log' -size +0 | sort); do k=$(grep 'error LNK2005' "$f" | grep -cvP 'LNK2005: .*\([^()\s]+\) already defined in (?:.*[\\/])?[^\\/ ]+?\.obj\s*$'); [ "$k" -gt 0 ] && { c=$((c + 1)); echo "  concerns: $f ($k lines)"; }; done
echo "INFO committed LNK2005 logs with library / C-symbol lines: $c"
# 4. respell_batch definer_check: a delete of a spelling a landed row outside the kit still defines is kept (rewitnessed); a delete nobody
#    else defines stays a delete. Positive: N3's case, ?ShowErrorMessage@CManager@NUISystem@@QAEXJ@Z at 0x0041DB84, still defined by
#    0x0041CFB2 (a same-TU stand-in body), with the kit row 0x0041E61B (the binder S1_01 respelt) as the old witness.
#    Negative control: ?CClass_dtor@@YIXPAVCClass@@@Z at 0x0099A430, bound only by its witness 0x00A379E0, passed as the kit row.
export ORPHAN_JOBS=${ORPHAN_JOBS:-2}
python3 - "$OUT" <<'PY' > "$OUT/definer_check.txt" 2>&1
import sys, os, importlib.util
out = sys.argv[1]; os.makedirs(os.path.join(out, '_work'), exist_ok=True)
sp = importlib.util.spec_from_file_location('rb', 'tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py'); rb = importlib.util.module_from_spec(sp); sp.loader.exec_module(rb)
tch = [('delete', '?ShowErrorMessage@CManager@NUISystem@@QAEXJ@Z', '0041db84', '0041e61b', 't'), ('add', '?X@@3HA', '00000000', '0041e61b', 't')]
r = rb.definer_check(tch, {'0041e61b'}, out); print('POS', r)
tch = [('delete', '?CClass_dtor@@YIXPAVCClass@@@Z', '0099a430', '00a379e0', 't')]
r2 = rb.definer_check(tch, {'00a379e0'}, out); print('NEG', r2)
PY
cat "$OUT/definer_check.txt"
grep -q "^POS \[('rewitness', '?ShowErrorMessage@CManager@NUISystem@@QAEXJ@Z', '0041db84', '0041cfb2'" "$OUT/definer_check.txt" && grep -q "('add', '?X@@3HA'" "$OUT/definer_check.txt" && ok "definer_check keeps the 0x0041DB84 line, rewitnessed to 0x0041CFB2" || bad "definer_check positive"
grep -q "^NEG \[('delete', '?CClass_dtor@@YIXPAVCClass@@@Z'" "$OUT/definer_check.txt" && ok "control: a delete nobody else defines stays a delete" || bad "definer_check negative"
git diff --quiet -- rebuild/oracles/reloc_bindings.tsv && ok "reloc_bindings.tsv restored" || bad "reloc_bindings.tsv not restored"
[ $fails -eq 0 ] && echo N4_TOOLS1_TEST_PASS || echo N4_TOOLS1_TEST_FAIL
