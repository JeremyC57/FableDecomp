#!/bin/bash
# test_p4b_tools_al.sh LEAFEQ_PY [WORKDIR] : fast test of ruling R1c in leafeq.py (P4B_TOOLS_AL). Run from a worktree root with the lane env
# sourced (cc.py compiles one tiny TU). Fixtures are that object with the leaf section's characteristics / bytes patched (synthetic, labelled).
set -u
LQ=$1; WD=${2:-$(mktemp -d)}; mkdir -p $WD/kit
LT=tools/decomp_pipeline/linux_lane/lane_tools; cp $LT/coordinator/objeq_rename.py $WD/; cp $LQ $WD/kit/leafeq.py
printf 'void __fastcall g();\nvoid __fastcall f() { g(); }\n' > $WD/tiny.cpp
python3 -I $LT/c32x/fx/cc.py $WD/tiny.cpp $WD/base.obj > $WD/cc.log 2>&1 || { echo "TEST ERROR: compile"; cat $WD/cc.log; exit 2; }
python3 - $WD <<'PY'
import sys, struct, os
wd = sys.argv[1]; sys.path.insert(0, wd)
from objeq_rename import coff, N
b = bytearray(open(wd + '/base.obj', 'rb').read())
secs, syms = coff(wd + '/base.obj')
d = [s for s in syms.values() if N(s['name']) == '?f@@YIXXZ' and s['sec'] > 0]; si = d[0]['sec'] - 1
nsec, = struct.unpack_from('<H', b, 2); opt, = struct.unpack_from('<H', b, 16); sh = 20 + opt + 40 * si
ch, = struct.unpack_from('<I', b, sh + 36); raw, = struct.unpack_from('<I', b, sh + 20)
def make(name, align_code=None, flip_byte=False, extra_bit=0):
    x = bytearray(b); c = ch
    if align_code is not None: c = (c & ~0x00F00000) | (align_code << 20)
    c |= extra_bit; struct.pack_into('<I', x, sh + 36, c)
    if flip_byte: x[raw] ^= 0xFF
    open(f'{wd}/{name}.obj', 'wb').write(x)
make('a16', 5); make('a1', 1); make('a1_bytes', 1, flip_byte=True); make('a1_write', 1, extra_bit=0x80000000)
PY
pass=0; fail=0
t() { # name expect(PASS|FAIL) want_accept(y|n) args...
  local n=$1 e=$2 w=$3; shift 3; out=$(python3 -I $WD/kit/leafeq.py "$@" '?f@@YIXXZ' '?f@@YIXXZ' 2>&1); last=$(echo "$out" | tail -1)
  acc=$(echo "$out" | grep -c '^LEAFEQ_R1C ALIGN_ACCEPT')
  wa=0; [ $w = y ] && wa=1
  if [[ "$last" == "LEAFEQ $e"* ]] && [ "$acc" = "$wa" ]; then echo "ok   $n: $(echo "$out" | tr '\n' ' ')"; pass=$((pass+1))
  else echo "FAIL $n: $(echo "$out" | tr '\n' ' ')"; fail=$((fail+1)); fi; }
t identical              PASS n --retail-addr 0122ae74 $WD/a16.obj $WD/a16.obj
t accept_16_to_1         PASS y --retail-addr 0122ae74 $WD/a16.obj $WD/a1.obj
t no_retail_addr         FAIL n $WD/a16.obj $WD/a1.obj
t both_fit_not_improved  FAIL n --retail-addr 0122ae70 $WD/a16.obj $WD/a1.obj
t new_does_not_fit       FAIL n --retail-addr 0122ae74 $WD/a1.obj $WD/a16.obj
t bytes_differ           FAIL n --retail-addr 0122ae74 $WD/a16.obj $WD/a1_bytes.obj
t other_bit_differs      FAIL n --retail-addr 0122ae74 $WD/a16.obj $WD/a1_write.obj
echo "P4B_TOOLS_AL test: $pass passed, $fail failed (synthetic fixtures: one compiled object, leaf section patched)"
[ $fail = 0 ]
