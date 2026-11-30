#!/usr/bin/env python3
"""noflag_why.py <inc_tree> <addrs.txt> <header relpath>: for each landed row (source and test), gcc cpp -H against <inc_tree>; reports
whether <header> is among the files the preprocessor opened (INCLUDED) or not (NOT_INCLUDED: the hclosure path is conditional), and the
hclosure-path header the row text includes directly. Text only. Repo root, python3 -I -B."""
import sys, re, subprocess, os
inc, af, hdr = sys.argv[1:4]; S = os.environ['S']
bc = open('rebuild/build_candidates.ps1', encoding='utf-8', errors='replace').read(); ent = {}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n\s*\}", bc, re.S):
    d = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
    if 'Address' in d: ent[d['Address'].lower()] = d
for a in open(af).read().split():
    d = ent[a]; fs = ['rebuild/src/compiled/' + d['Source']] + (['rebuild/tests/' + d['TestSource']] if d.get('TestSource') else [])
    for f in fs:
        r = subprocess.run(['cpp', '-H', '-P', '-nostdinc', '-undef', '-D_MSC_VER=1310', '-D_M_IX86=600', '-D_WIN32', '-x', 'c++', '-I', inc,
                            '-I', S + '/stubinc_equiv', '-idirafter', os.path.abspath('rebuild/include'), f], capture_output=True, text=True, errors='replace')
        opened = [l.lstrip('. ').strip() for l in r.stderr.splitlines() if l.startswith('.')]
        hit = any(o.endswith('/' + hdr) for o in opened)
        direct = re.findall(r'^\s*#\s*include\s+"([^"]+)"', open(f, encoding='utf-8', errors='replace').read(), re.M)
        print(a, 'src' if 'src/' in f else 'test', 'INCLUDED' if hit else 'NOT_INCLUDED', ' '.join(direct), sep='\t')
