#!/usr/bin/env python3
"""test_shared_header_includer.py (P3, coordinator 2026-12-18), no compiler, no tree edit:
  (a) brebind.shared_header finds a class's definition in ANY rebuild/include header, exact class and namespace (not only engine/<Class>.h);
      a forward declaration, a nested class or another namespace does not count; two defining headers -> Left shared_header_ambiguous;
  (b) pl_kit.sh stops loudly when route B cannot import clang.cindex (it used to discard brebind's stderr and port nothing);
  (c) reserved.kit_report: an OWNERS-only address of a kit that replaces a shared header is RESERVED_INCLUDER_OK, not a hit; the same
      address edited (FILES / DECISIONS / ...), in a kit with no header, or a row of another unlanded kit stays a hit.
Needs FABLE_PYLIB (the clang package) for (a), as brebind.py does."""
import os, sys, re, shutil, subprocess, tempfile
sys.dont_write_bytecode = True
H = os.path.dirname(os.path.abspath(__file__)); P5 = os.path.dirname(H)
sys.path.insert(0, H); sys.path.insert(0, P5); sys.path.insert(0, P5 + '/autoport')
fails = []
def ok(c, m):
    if not c: fails.append(m)

# (a)
import brebind as B
root = tempfile.mkdtemp(); inc = root + '/rebuild/include'; os.makedirs(inc + '/engine'); os.makedirs(inc + '/other')
open(inc + '/engine/CEngineTextureMorph.h', 'w').write('class CEngineTextureMorph { int a; };\n/* class Fake { }; */\n#define X "class Str {"\nclass CEngineTextureMorphSet {\npublic:\n  struct Inner { int b; };\n  void f() { if (1) { } }\n};\n')
open(inc + '/engine/Pal.h', 'w').write('class CFwd;\nnamespace NEnvironmentInternal {\nclass CEnvironmentThemeSetDay : public CBase {\n  int x;\n};\n}\nnamespace NOther { struct CDup { }; }\n')
open(inc + '/other/Dup.h', 'w').write('namespace NOther {\nstruct CDup { int y; };\n}\n')
ok(B.shared_header(['CEngineTextureMorphSet'], root) == 'engine/CEngineTextureMorph.h', 'a1 any header')
ok(B.shared_header(['NEnvironmentInternal', 'CEnvironmentThemeSetDay'], root) == 'engine/Pal.h', 'a2 namespaced')
ok(B.shared_header(['CEnvironmentThemeSetDay'], root) is None, 'a3 wrong namespace')
ok(B.shared_header(['CFwd'], root) is None, 'a4 forward declaration')
ok(B.shared_header(['Inner'], root) is None, 'a5 nested class')
ok(B.shared_header(['Fake'], root) is None and B.shared_header(['Str'], root) is None, 'a6 comment / string')
try: B.shared_header(['NOther', 'CDup'], root); ok(False, 'a7 ambiguous not refused')
except B.Left as e: ok(e.reason == 'shared_header_ambiguous', 'a7 reason ' + e.reason)
open(inc + '/engine/CEngineTextureMorphSet.h', 'w').write('class CEngineTextureMorphSet;\n')
ok(B.shared_header(['CEngineTextureMorphSet'], root) == 'engine/CEngineTextureMorphSet.h', 'a8 engine/<Class>.h first (unchanged rule)')
shutil.rmtree(root)

# (b)
src = open(P5 + '/pl_kit.sh').read()
ok(not re.search(r'brebind\.py[^\n]*2>/dev/null', src), 'b1 brebind stderr still discarded')
blk = re.search(r'(?ms)^if \[ -s \$K/B\.tsv \ ]; then.*?^fi$', src.replace('-s $K/B.tsv ]', '-s $K/B.tsv \\ ]')) or re.search(r'(?ms)^if \[ -s \$K/B\.tsv \]; then.*?^fi$', src)
ok(blk is not None, 'b2 route B block not found')
if blk:
    d = tempfile.mkdtemp(); os.makedirs(d + '/w'); open(d + '/B.tsv', 'w').write('00000000\t00000000\tP\tX\n')
    os.makedirs(d + '/hport'); open(d + '/hport/brebind.py', 'w').write('print("{}")\n')
    env = {k: v for k, v in os.environ.items() if k not in ('FABLE_PYLIB', 'PYTHONPATH')}; env.update(K=d, P5DIR=d, PYTHONPATH=d + '/none')
    q = subprocess.run(['bash', '-c', 'set -u; ' + blk.group(0) + '\necho REACHED_END'], env=env, capture_output=True, text=True)
    ok(q.returncode == 1 and 'clang.cindex' in q.stdout and 'REACHED_END' not in q.stdout, 'b3 no loud stop: rc %s %r' % (q.returncode, q.stdout[-200:]))
    shutil.rmtree(d)

# (c)
import reserved as R
R._c.clear(); R._c.update(adr={'00402510': 'plan5/SHARED_ROWS.tsv row of lanes A,C', '00777777': 'pending kit P1_X_1 (not landed)'}, hdr={}, kitrows={'00777777': 'pending kit P1_X_1 (not landed)'}, own={})
def mk(files, extra=None):
    k = tempfile.mkdtemp()
    open(k + '/OWNERS.tsv', 'w').write('address\tleaf\n00402510\t?GFMain@@YAXXZ\n00777777\t?F@@YAXXZ\n')
    open(k + '/FILES.tsv', 'w').write('staged_path\tsha1\n' + ''.join(f + '\tx\n' for f in files))
    for n, body in (extra or {}).items(): open(k + '/' + n, 'w').write(body)
    return k
h, o = R.kit_report(mk(['rebuild/include/engine/NUISystem_CIME.h', 'rebuild/src/compiled/00/40/CIME_Enable_00404f40.cpp']))
ok([l.split('\t')[0] for l in o] == ['00402510'] and 'RESERVED_INCLUDER_OK' in o[0], 'c1 includer not ok: %r' % o)
ok([l.split('\t')[0] for l in h] == ['00777777'], 'c2 another kit row must stay a hit: %r' % h)
h, o = R.kit_report(mk(['rebuild/include/engine/NUISystem_CIME.h', 'rebuild/src/compiled/00/40/GFMain_00402510.cpp']))
ok('00402510' in [l.split('\t')[0] for l in h] and not o, 'c3 edited row must be a hit')
h, o = R.kit_report(mk(['rebuild/src/compiled/00/40/CIME_Enable_00404f40.cpp']))
ok('00402510' in [l.split('\t')[0] for l in h] and not o, 'c4 no replaced header: hit')
h, o = R.kit_report(mk(['rebuild/include/engine/NUISystem_CIME.h'], {'DECISIONS.tsv': 'address\tnew_symbol\n00402510\t?x@@YAXXZ\n'}))
ok('00402510' in [l.split('\t')[0] for l in h] and not o, 'c5 decided row: hit')
print('test_shared_header_includer: ' + ('OK' if not fails else 'FAIL\n  ' + '\n  '.join(fails))); sys.exit(1 if fails else 0)
