#!/usr/bin/env python3
# twin_one.py <header rel to rebuild/include> <test name in rebuild/tests/portable> <workdir> : every step of
# tools/decomp_pipeline/portable_twins_check.py for one helper header and its dual-path test, with that tool's own runners (imported
# from the tree this runs in; run from the repo root under the lane env): vc71-hdr-asm, vc71-hdr-portable, vc71-asm, vc71-dual,
# vc71-portable, gxx-hdr, gxx-portable, gxx-m32-compile. Prints one line per step; exit 0 when every step is PASS / OK (gxx-m32 may be
# SKIPPED for want of 32-bit glibc headers, as in the whole-tree tool).
import sys, os
from pathlib import Path
sys.path.insert(0, os.path.join(os.getcwd(), 'tools', 'decomp_pipeline')); sys.dont_write_bytecode = True
import portable_twins_check as P
hdr, test, work = P.INC / sys.argv[1], P.TESTS / sys.argv[2], Path(sys.argv[3]); work.mkdir(parents=True, exist_ok=True)
rel = hdr.relative_to(P.INC).as_posix(); tu = work / f'hdr_{hdr.stem}.cpp'
tu.write_text(f'#include "{rel}"\n#include "{rel}"\nint fable_hdr_{hdr.stem}_tu;\n', encoding='utf-8')
res = []
def rec(subject, step, st, msgs):
    res.append(st); print(f'{subject:40} {step:18} {st}' + (f'   {msgs[-1].strip()}' if msgs else ''), flush=True)
run = P.vc71_runner()
for step, defs in (('vc71-hdr-asm', []), ('vc71-hdr-portable', ['/DFABLE_PORTABLE'])):
    st, m = run(tu, defs, work, link=False); rec(rel, step, st, m)
for step, defs in P.VC_MODES:
    st, m = run(test, defs, work); rec(test.name, step, st, m)
st, m = P.gxx(tu, work, ['-c', '-o', str(work / 'hdr.o')], run=False); rec(rel, 'gxx-hdr', st, m)
st, m = P.gxx(test, work, []); rec(test.name, 'gxx-portable', st, m)
st, m = P.gxx(test, work, ['-m32'], run=False); rec(test.name, 'gxx-m32-compile', st, m)
bad = [s for s in res if s not in ('PASS', 'OK', 'OK_WARN', 'SKIPPED')] + [s for s in res[:-1] if s == 'SKIPPED']
print('TWIN_STEPS', len(res), 'FAILED', len(bad)); sys.exit(1 if bad else 0)
