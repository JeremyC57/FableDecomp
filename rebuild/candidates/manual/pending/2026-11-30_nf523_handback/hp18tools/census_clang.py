#!/usr/bin/env python3
"""census_clang.py <inc_tree> <addrs.txt> <out.tsv> <regex>: a fast screen for a symbol census (not a proof): each landed row's source
compiled by clang (i686-pc-windows-msvc, MSVC mangling, -O0, the row's catalog /D defines) to a scratch object; every symbol matching
<regex> is listed with DEF (section > 0) / UND. Rows clang cannot compile are listed CLANG_FAIL (they go to the VC7.1 census).
Hits are confirmed with VC7.1 objects (census_cc.py). Repo root, python3 -I -B, S set."""
import sys, os, re, subprocess, tempfile
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv; sys.argv = ['x']; import naming_status as ns; sys.argv = argv
inc, af, outp, rx = sys.argv[1:5]; R = re.compile(rx); S = os.environ['S']; ent = ns.landed_rows()
tmp = os.path.join(os.path.dirname(os.path.abspath(outp)), 'clang_tmp'); os.makedirs(tmp, exist_ok=True)
out = ['address\tstatus\tsymbols']
for a in open(af).read().split():
    e = ent.get(a)
    if not e: out.append(f'{a}\tNOT_LANDED\t'); continue
    src = 'rebuild/src/compiled/' + e['Source']; o = f'{tmp}/{a}.o'
    defs = ['-D' + f[2:] for f in (e.get('CompilerFlags') or '').split() if f.startswith('/D')]
    cmd = ['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=13.10',
           '-w', '-Xclang', '-fno-wchar', '-O0', '-I' + inc, '-idirafter', '/home/user/FableDecomp/rebuild/include', '-isystem', S + '/wine/vc71/include',
           '-D_MSC_VER=1310'] + defs + ['-c', src, '-o', o]
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=300)
    if r.returncode: out.append(f'{a}\tCLANG_FAIL\t'); continue
    t = subprocess.run(['objdump', '-t', o], capture_output=True, text=True).stdout
    hits = set()
    for l in t.splitlines():
        m = re.search(r'\(sec\s+(-?\d+)\).*\s(\S+)$', l)
        if m and R.search(m.group(2)): hits.add(('DEF' if int(m.group(1)) > 0 else 'UND') + ':' + m.group(2))
    out.append(f'{a}\t{"HIT" if hits else "NONE"}\t{" ".join(sorted(hits))}')
open(outp, 'w').write('\n'.join(out) + '\n'); print('CLANG_CENSUS_DONE', len(out) - 1)
