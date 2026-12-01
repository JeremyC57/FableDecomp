#!/usr/bin/env python3
"""lay569.py <outdir> <tag> <head.cpp> <new.cpp> <class> [srcdir]: clang MS-ABI record layout (as layout490's flags) of <class> in each TU;
compares every top-level field / base line (offset + name, type ignored) and sizeof. Verdict SAME_OFFSETS / DIFF / NO_DUMP."""
import sys, os, re, subprocess
S = os.environ['S']; R = '/home/user/FableDecomp'
out, tag, h, n, q = sys.argv[1:6]; sd = sys.argv[6] if len(sys.argv) > 6 else R + '/rebuild/src/compiled'
CL = ['clang++', '-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10', '-fsyntax-only',
      '-w', '-Wno-address-of-temporary', '-Xclang', '-fno-wchar', '-I' + R + '/rebuild/include', '-I' + R + '/rebuild/src/compiled', '-I' + sd,
      '-isystem', S + '/wine/vc71/include', '-Xclang', '-fdump-record-layouts']
def dump(src, side):
    t = open(src, encoding='utf-8').read() + '\ntypedef char z569_layout_probe[sizeof(%s)];\n' % q
    p = os.path.join(out, '_lay569_%s_%s.cpp' % (tag, side)); open(p, 'w', encoding='utf-8').write(t)
    r = subprocess.run(CL + [p], capture_output=True, text=True, timeout=600)
    os.replace(p, p + '.txt')
    for b in r.stdout.split('*** Dumping AST Record Layout')[1:]:
        ls = b.strip('\n').splitlines()
        if ls and re.match(r'\s*0 \| (class|struct) %s( \(empty\))?$' % re.escape(q), ls[0]):
            end = next((i for i, l in enumerate(ls) if l.strip() == ''), len(ls)); return ls[:end]
    return None
def fields(ls):
    f = []
    for l in ls[1:]:
        m = re.match(r'\s*(\d+)(?::\d+-\d+)? \|(\s+)(.*)$', l)
        if not m: 
            m2 = re.search(r'sizeof=(\d+)', l)
            if m2: f.append(('sizeof', m2.group(1)))
            continue
        depth = len(m.group(2)); txt = m.group(3)
        if depth > 3: continue   # top level fields / bases of q only
        name = txt.split()[-1] if not txt.endswith(')') else txt
        f.append((m.group(1), name))
    return f
a, b = dump(h, 'head'), dump(n, 'new')
open(os.path.join(out, 'lay569_%s.txt' % tag), 'w').write('HEAD\n' + '\n'.join(a or ['NO_DUMP']) + '\nNEW\n' + '\n'.join(b or ['NO_DUMP']) + '\n')
if not a or not b: print(tag, q, 'NO_DUMP'); sys.exit()
fa, fb = fields(a), fields(b)
print(tag, q, 'SAME_OFFSETS' if fa == fb else 'DIFF', len(fa), len(fb))
if fa != fb:
    for x in sorted(set(fa) ^ set(fb)): print('  ', x)
