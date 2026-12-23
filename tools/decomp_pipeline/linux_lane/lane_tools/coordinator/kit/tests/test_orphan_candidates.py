#!/usr/bin/env python3
"""orphan_check.py --symbols: every row whose object defines the name is a candidate, also when its own text does not say so. Needs gcc cpp, no compiler:
in the small tree below no row can be compiled, so the tool lists each candidate as COMPILE_FAIL. First case ??MCCharString@@QBE_NABV0@@Z (kit B_CHARLESS_1):
0x004B2510, 0x004B3CE0, 0x004B4260 (thin rows of 0x004B5500) and 0x009C4330, 0x009C4440 (of 0x009C53A0) define it and were missed.
Run: python3 test_orphan_candidates.py [KIT_DIR]   (KIT_DIR: another version of the kit tools, e.g. the unpatched one, which must fail)"""
import os, re, shutil, subprocess, sys, tempfile
KIT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
CO = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')   # objeq_rename.py
LESS, CLEAR = '??MCCharString@@QBE_NABV0@@Z', '?Clear@CCharString@@QAEXXZ'
CTOR = '??$?0VCThingAlpha@@@?$CHandle@VCThingBeta@@@@QAE@ABV?$CHandle@VCThingAlpha@@@@@Z'
HEAD = 'class CCharString {\npublic:\n    bool operator<(const CCharString& other) const { return Compare(other) < 0; }\n    int Compare(const CCharString&) const;\n    void Clear() { }\n};\n'
thin = lambda p: '// a second function of the unit\n#include "../src/compiled/%s"\n' % p
ROWS = {'004b5500': '#include "fable_string.h"\nbool f(CCharString& a, CCharString& b) { return a < b; }\n', '009c53a0': '#include "fable_string.h"\nvoid g(CCharString* a) { a->Clear(); }\n',
        '004b2510': thin('00/4b/U_004b5500.cpp'), '004b3ce0': thin('00/4b/U_004b5500.cpp'), '004b4260': thin('00/4b/U_004b5500.cpp'), '009c4330': thin('00/9c/U_009c53a0.cpp'), '009c4440': thin('00/9c/U_009c53a0.cpp'),
        '01210010': thin('00/4b/U_004b2510.cpp'),                                                          # a thin row of a thin row
        '00a00010': '#define P(a, b) a##b\nclass P(CChar, String);\n',                                     # the name is pasted; only the symbol cache knows it
        '00c00010': 'class CThingAlpha; class CThingBeta;\ntemplate <class T> class CHandle { };\n',       # a template member: no class name directly after the operator code
        # controls: none of them may be a candidate of LESS
        '00b00010': 'int h() { return 1; }\n', '00b00020': thin('00/b0/U_00b00010.cpp'),                   # a unit that names nothing, and its thin row
        '00b00030': 'class CCharString;\nvoid k(CCharString*) { }\n', '00b00040': 'class CThingAlpha;\n'}  # names the class, no operator (its cache entry only references it)
CACHE = {'00a00010': f'D\t{LESS}\n', '00b00030': f'U\t{LESS}\n', '00b00010': f'D\t{LESS}X\n'}
FIVE = {'004b2510', '004b3ce0', '004b4260', '009c4330', '009c4440'}
# a stand-in for the compiler: notes the row, and in the last case writes an object that defines LESS when the row is one of the two units or a thin row
CC = '''import os, struct, sys
src, obj = sys.argv[1:3]; open(os.environ['CC_LOG'], 'a').write(os.path.basename(src) + '\\n')
if os.environ.get('CC_SYM') is None: sys.exit(1)
n = os.environ['CC_SYM'].encode() + b'\\0'
open(obj, 'wb').write(struct.pack('<HHIIIHH', 0x14c, 1, 0, 60, 1, 0, 0) + struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, 0, 0, 0, 0, 0, 0, 0x60500020) + struct.pack('<IIIhHBB', 0, 4, 0, 1, 0x20, 2, 0) + struct.pack('<I', 4 + len(n)) + n)
'''
def candidates(sym, emit=None):
    with tempfile.TemporaryDirectory() as t:
        co = os.path.join(t, 'lt', 'coordinator'); shutil.copytree(KIT, os.path.join(co, 'kit'), ignore=shutil.ignore_patterns('tests', '__pycache__')); shutil.copy(os.path.join(CO, 'objeq_rename.py'), co)
        def put(p, s): p = os.path.join(t, p); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(s)
        ps = ''
        for a, s in ROWS.items():
            src = f'{a[:2]}/{a[2:4]}/U_{a}.cpp'; put('tree/rebuild/src/compiled/' + src, s); ps += f"    [pscustomobject]@{{\n        Address = '{a}'\n        Source = '{src}'\n    }}\n"
        put('tree/rebuild/build_candidates.ps1', ps); put('tree/rebuild/include/fable_string.h', HEAD); put('syms.txt', sym + '\n'); put('lt/c32x/fx/cc.py', CC); os.makedirs(os.path.join(t, 'cache'))
        for a, s in CACHE.items(): put(f'cache/{a}.{"0" * 40}.tsv', s)
        env = dict(os.environ, S=t, ORPHAN_CACHE=os.path.join(t, 'cache'), PP_CACHE=os.path.join(t, 'pp'), ORPHAN_JOBS='3', CC_LOG=os.path.join(t, 'cc.log'), **({'CC_SYM': emit} if emit else {}))
        r = subprocess.run([sys.executable, '-B', os.path.join(co, 'kit', 'orphan_check.py'), '--symbols', os.path.join(t, 'syms.txt'), '-', os.path.join(t, 'out'), '-', '-'], cwd=os.path.join(t, 'tree'), env=env, capture_output=True, text=True)
        assert r.returncode == 0, r.stdout + r.stderr
        got = {tuple(l.split('\t')[1:3]) for l in open(os.path.join(t, 'out', 'ORPHANS.tsv')).read().splitlines()[1:]}
        assert all(u == ('defines' if emit else 'compile') for _, u in got), got
        return {a for a, _ in got}, sorted(re.findall(r'U_(\w+)\.cpp', open(os.path.join(t, 'cc.log')).read())) if emit else None
ALL = FIVE | {'004b5500', '009c53a0', '01210010', '00a00010'}
CASES = [('operator<: the units, the five thin rows, a thin row of a thin row, a row known from the cache', LESS, ALL),
         ('a plain member: the same units and thin rows, and the row that only names the class is out', CLEAR, FIVE | {'004b5500', '009c53a0', '01210010'}),
         ('a template member: the row that names all its classes, not the one that names one', CTOR, {'00c00010'})]
bad = 0
for n, s, want in CASES:
    got, _ = candidates(s); ok = got == want; bad += not ok; print('ok  ' if ok else 'FAIL', n, '' if ok else f'\n     missed {sorted(want - got)} extra {sorted(got - want)}')
got, cc = candidates(LESS, LESS); ok = got == ALL and cc == ['004b5500', '009c53a0', '00a00010']; bad += not ok
print('ok  ' if ok else 'FAIL', 'with a compiler: all of them listed as definers, each unit compiled once', '' if ok else f'\n     missed {sorted(ALL - got)} extra {sorted(got - ALL)}, compiled {cc}')
print(f'{len(CASES) + 1} cases, {bad} failed'); sys.exit(1 if bad else 0)
