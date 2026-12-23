#!/usr/bin/env python3
"""cc.py [--hdr DIR] FILE.cpp [...]: compiles each file as the row its name ends with (flags, toolset and grading of verify_and_land.py, as the census does), in
$C5's own folder and Wine prefix; prints the grade of the row's own function, then grade.py's verdict on every engine class table of the object. Nothing is landed."""
import os, re, sys, json, io, contextlib, subprocess, hashlib
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
A = [os.path.abspath(x) if os.path.exists(x) else x for x in sys.argv[1:]]
if '--hdr' in A: i = A.index('--hdr'); os.environ['FABLE_HDR_OVERLAY'] = A[i + 1]; del A[i:i + 2]
q = '-q' in A; A = [x for x in A if x != '-q']
import grade
ROOT = os.environ['FABLE_ROOT']; os.chdir(ROOT); sys.path.insert(0, ROOT + '/tools/decomp_pipeline')
import verify_and_land as V
def run_tool(exe, args, e, _t=40):
    cmd = ['nice', '-n', '15'] + ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args); o = open(os.environ['S'] + '/research/C5/tmp/cl.out', 'w+')
    try: r = subprocess.run(cmd, stdout=o, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, env=e, timeout=_t).returncode
    except subprocess.TimeoutExpired: r = 124
    o.seek(0); t = o.read(); return subprocess.CompletedProcess(cmd, r, t, '')
V.run_tool = run_tool
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
def entry(a):
    i = ps.find("Address = '%s'" % a); i = i if i >= 0 else ps.lower().find("address = '%s'" % a); j = ps.rfind('@{', 0, i)
    return dict(re.findall(r"(\w+) = '([^']*)'", ps[j:ps.find('\n    }', i)]))
CAT = {}
for l in open('rebuild/oracles/auto-re-candidates.tsv'):
    x = l.rstrip('\n').split('\t'); CAT[x[0].lower()] = x
def one(f):
    a = os.path.basename(f)[-12:-4]; kv = entry(a); src = open(f, encoding='utf-8', errors='replace').read(); m = re.search(r'^//\s*Leaf:\s*(\S+)', src, re.M)
    fl = kv.get('CompilerFlags', '').split(); extra = [x for x in fl if x not in ('/O2', '/Oy', '/W3')]
    if fl and any(re.match(r'/O[12sxtdgib]', x) for x in fl) and '/Oy' not in fl and '/Oy-' not in extra: extra.append('/Oy-')
    V.use_toolset(kv.get('Compiler', '')); work = Path(os.environ['S'] + '/research/C5/tmp/obj/' + a); work.mkdir(parents=True, exist_ok=True)
    st, built, sec = V.parity_of(V.vc71(src), a, m[1] if m else CAT[a][1].split('::')[-1], bytes.fromhex(CAT[a][3]), work, V.env(), extra=extra); obj = work / (a + '.obj')
    lf = m[1] if m else ''; own = os.path.basename(next(iter(Path('rebuild/src/compiled/%s/%s' % (a[:2], a[2:4])).glob('*_%s.cpp' % a)), Path('-')).name).split('_')[0]
    if st.startswith('DIFFER') and obj.exists():               # the Leaf line names no symbol of the object (or a destructor that is virtual now): the largest function was graded
        L = [x.split()[-1] for x in subprocess.run(['objdump', '-t', str(obj)], capture_output=True, text=True).stdout.splitlines() if re.search(r'\(sec +[1-9]\d*\).*\(ty +20\)\(scl +2\)', x)]
        if lf not in L:
            stem = re.sub(r'\W', '', lf.lstrip('~?01_')[:18])
            for alt in [x for x in L if x[:3] in ('??1', '??0') and (stem and stem in x or x[3:].split('@')[0] in own or x[3:].split('@')[0] in os.path.basename(f))]:
                st2, _, _ = V.parity_of(V.vc71(src), a, alt, bytes.fromhex(CAT[a][3]), work, V.env(), extra=extra)
                if st2 in ('MATCH', 'RELOCATION_MATCH'): st = st2; print(a, 'LEAF', lf, '->', alt); open(os.environ['S'] + '/research/C5/tmp/LEAF.tsv', 'a').write('%s\t%s\t%s\n' % (a, lf or '(none)', alt)); break
    print(a, st, ' '.join(extra)); t = {}
    if st == 'SRC_FAIL':
        for l in open(os.environ['S'] + '/research/C5/tmp/cl.out').read().splitlines():
            if 'error' in l: print('   ', l[-230:]); break
    elif obj.exists():
        for nm, sy in sorted(grade.tables(obj.read_bytes()).items()):
            al = os.environ.get('C5ALIAS', ''); v, ln = grade.check(nm, sy)
            t[nm] = v
            if v and not q: print('   ', nm, v); print('\n'.join('    ' + x[:300] for x in ln if ' BAD' in x)) if any(' BAD' in x for x in ln) else None
            elif not v and not q: print('    (not in the list)', nm, len(sy))
    return a, st, t
if __name__ == '__main__':
    for f in A: one(f)
