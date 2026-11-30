#!/usr/bin/env python3
"""alone.py <inc_tree> <outdir> <mode> [header list file]: HP8 item 1, compile every engine/*.h of <inc_tree> alone.

Per header H a one-line TU <outdir>/tu/<H>.cpp: `#define X` for each base opt-in X the header states it needs (an
`#ifndef X` followed within 3 lines by an `#error ... before including it`), then `#include "engine/<H>.h"`.
mode vc : VC7.1 cl /Zs with the catalog defaults (verify_and_land.BASE_FLAGS + row_defines), FABLE_ROOT must name a root whose
          rebuild/include is <inc_tree> (verify_and_land.env() puts it on INCLUDE); one cl process per TU (60 s cap: TIMEOUT), results appended to <outdir>/vc.partial so a rerun resumes.
mode clang : clang -fsyntax-only as HP7's gen_port probe (i686-pc-windows-msvc, -fno-wchar, VC7.1 include as -isystem).
Writes <outdir>/<mode>.tsv: header, verdict PASS|FAIL, opt-ins, first error lines (file(line): code msg).
Run from the repo root with the lane env sourced, python3 -I -B. Writes only into <outdir>."""
import sys, os, re, subprocess
from pathlib import Path
inc, out, mode = sys.argv[1], sys.argv[2], sys.argv[3]
only = set(open(sys.argv[4]).read().split()) if len(sys.argv) > 4 else None
os.makedirs(out + '/tu', exist_ok=True)
hs = sorted(f[:-2] for f in os.listdir(inc + '/engine') if f.endswith('.h'))
if only: hs = [h for h in hs if h in only]
def base_optins(t):
    L = t.split('\n'); res = []
    for i, l in enumerate(L):
        m = re.match(r'\s*#\s*ifndef\s+(FABLE_\w+)\s*$', l)
        if m and any('#error' in x and 'before including' in x for x in L[i + 1:i + 4]): res.append(m.group(1))
    return list(dict.fromkeys(res))
tus = {}
for h in hs:
    t = open(f'{inc}/engine/{h}.h', encoding='utf-8', errors='replace').read()
    ops = base_optins(t)
    p = f'{out}/tu/{h}.cpp'
    open(p, 'w').write(''.join(f'#define {m}\n' for m in ops) + f'#include "engine/{h}.h"\n')
    tus[h] = (p, ops)
res = {}
if mode == 'vc':
    sys.path.insert(0, 'tools/decomp_pipeline')
    import verify_and_land as V
    e = V.env(); flags = list(V.BASE_FLAGS); flags += V.row_defines(flags)
    part = f'{out}/vc.partial'
    done = {}
    if os.path.exists(part):
        for l in open(part):
            q = l.rstrip('\n').split('\t'); done[q[0]] = q[1:] if q[1:] != ['-'] else []
    pf = open(part, 'a')
    for h in tus:
        if h in done: res[h] = done[h]; continue
        # Wine cl 13.10 hangs on a hit #error (GOTCHAS line 2): a clang -E pre-pass in MSVC 13.10 mode finds it first
        pp = subprocess.run(['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility',
                             '-fms-compatibility-version=13.10', '-w', '-Xclang', '-fno-wchar', '-D_USE_ANSI_CPP', '-I' + inc, '-isystem',
                             os.environ['S'] + '/wine/vc71/include', '-E', '-o', os.devnull, tus[h][0]], capture_output=True, text=True, errors='replace')
        herr = [l for l in pp.stderr.split('\n') if ' error: ' in l]
        # ALONE_ITER=1: the header's stated contract (`#error ... define X [and Y] first / before including it`, raised with no
        # opt-in of ours defined beyond earlier contract macros) adds X / Y, up to 4 rounds; the TU and its opt-ins column follow
        for _ in range(4 if os.environ.get('ALONE_ITER') else 0):
            if not herr: break
            msg = re.sub(r'^.*? error: ', '', herr[0])
            add = [x for x in re.findall(r'\b(FABLE_RETAIL_\w+)\b', msg) if x not in tus[h][1]] if re.search(r'\bdefine\b', msg) and not re.search(r'cannot be combined|needs FABLE|declares the|view', msg) else []
            if not add: break
            tus[h] = (tus[h][0], tus[h][1] + add)
            open(tus[h][0], 'w').write(''.join(f'#define {m}\n' for m in tus[h][1]) + f'#include "engine/{h}.h"\n')
            pp = subprocess.run(pp.args, capture_output=True, text=True, errors='replace')
            herr = [l for l in pp.stderr.split('\n') if ' error: ' in l]
        if herr:
            errs = ['CPP_ERROR ' + re.sub(r'^.*?error: ', '', herr[0])]
            res[h] = errs; pf.write(h + '\t' + errs[0][:300].replace('\t', ' ') + '\n'); pf.flush(); continue
        cmd = ([V.WINE] if V.WINE else []) + [str(V.CL_EXE)] + V.tool_args(['/nologo', '/Zs'] + flags + [tus[h][0]])
        try:
            r = subprocess.run(cmd, capture_output=True, text=True, errors='replace', env=e, timeout=60)
            errs = [l.strip() for l in (r.stdout + r.stderr).split('\n') if re.search(r'\b(error|fatal error) C\d+', l)]
            if r.returncode and not errs: errs = [f'rc {r.returncode} with no error line']
        except subprocess.TimeoutExpired:
            errs = ['TIMEOUT 60s']
        res[h] = errs; pf.write(h + '\t' + ('\t'.join(x[:300].replace('\t', ' ') for x in errs[:3]) or '-') + '\n'); pf.flush()
else:
    S = os.environ['S']
    for h, (p, ops) in tus.items():
        r = subprocess.run(['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility',
                            '-fms-compatibility-version=13.10', '-w', '-Xclang', '-fno-wchar', '-I' + inc, '-isystem',
                            S + '/wine/vc71/include', '-fsyntax-only', p], capture_output=True, text=True, errors='replace')
        res[h] = [l for l in r.stderr.split('\n') if ' error: ' in l]
with open(f'{out}/{mode}.tsv', 'w') as f:
    f.write('header\tverdict\toptins\tfirst_errors\n')
    for h in hs:
        e = res.get(h, [])
        f.write(f"{h}\t{'FAIL' if e else 'PASS'}\t{'+'.join(tus[h][1]) or '-'}\t{' || '.join(x[:300] for x in e[:3]) or '-'}\n")
print('done', sum(1 for h in hs if res.get(h)), 'fail of', len(hs))
