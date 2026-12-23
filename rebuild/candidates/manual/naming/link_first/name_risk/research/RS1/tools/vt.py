"""vt.py: the class tables of a source file as clang (32-bit MSVC target) lays them out, and of an object as cl wrote it. Tables only: says
nothing about the bytes of the code.   vt.py check20   compares both on tables that are already right against Fable.exe's slot order."""
import sys, os, struct, subprocess, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from base import *
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import lkcommon as L
LP = S + '/lanes/LK2/lp4'
CL = ['nice', '-n', '10', 'clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fdelayed-template-parsing',
      '-std=c++98', '-w', '-fno-rtti', '-ferror-limit=5', '-nostdinc', '-S', '-emit-llvm', '-O0', '-Xclang', '-disable-llvm-passes', '-o', '-', '-x', 'c++']
flags = {r['addr']: r['flags'] for r in rd(LP + '/rows.tsv')}
def clang(o, text=None, inc=None, extra=()):
    """({table: [slot names]}, error text); text: another content for the row's source, compiled at its own path; inc: folders searched before the repo's headers"""
    d = [f for f in flags.get(o, '').split() if f.startswith('/D')]
    a = CL + ['-D' + f[2:] for f in d] + ['-I' + x for x in (inc or [])] + ['-I' + INC, '-isystem', S + '/sdk/vs2003/include'] + list(extra)
    if '/EHsc' in flags.get(o, '') or '/GX' in flags.get(o, ''): a.append('-fexceptions')
    if text is None: r = subprocess.run(a + [src(o)], capture_output=True, text=True, errors='replace')
    else: r = subprocess.run(a + ['-I' + os.path.dirname(src(o)), '-'], input=text, capture_output=True, text=True, errors='replace', cwd=os.path.dirname(src(o)))
    if r.returncode: return None, r.stderr[:600]
    return parse(r.stdout), ''
def parse(ir):
    const, out = {}, {}
    for l in ir.split('\n'):
        m = re.match(r'(@\d+|@"\?\?_7[^"]*") = .*?\bconstant (.*)$', l)
        if m and '[' in l:
            const[m.group(1)] = [groups(x) for x in re.findall(r'\[\d+ x ptr\] \[([^\]]*)\]', m.group(2))] or None
        m2 = re.match(r'@"(\?\?_7[^"]*)" = .*alias ptr, .*?(@\d+), i32 0, i32 (\d+), i32 (\d+)', l)
        if m2 and const.get(m2.group(2)): out[m2.group(1)] = const[m2.group(2)][int(m2.group(3))][int(m2.group(4)):]
        elif m and m.group(1)[1] == '"' and const[m.group(1)]: out[m.group(1)[2:-1]] = const[m.group(1)][0]
    return out
def groups(x): return [('__purecall' if y in ('_purecall', '__purecall') else y.replace('\\01', '')) for y in (a or b for a, b in re.findall(r'ptr @(?:"([^"]*)"|([\w$]+))', x))]
def tables(o, ob=None):
    ob = ob or L.Obj(open(f'{LP}/obj/{o}.obj', 'rb').read()); out = {}
    for nm, sec, val, scl, _ in list(ob.syms.values()):
        if sec > 0 and scl == 2 and nm.startswith('??_7'):
            rel = {r[0]: r for r in ob.relocs(sec)}; n = (len(ob.data(sec)) - val) // 4
            out[nm] = [ob.syms[rel[val + 4*i][1]][0] if val + 4*i in rel else None for i in range(n)]
            while out[nm] and out[nm][-1] is None: out[nm].pop()
    return out
def norm(n): return L.blank(re.sub(r'^\?\?_E', '??_G', n)) if n else n
def same(a, b): return [norm(x) for x in a] == [norm(x) for x in b]
