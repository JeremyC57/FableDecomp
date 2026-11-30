#!/usr/bin/env python3
"""tucheck.py <inc_tree> <tu_dir> <out.tsv> <mode vc|clang>: compile every <tu_dir>/*.cpp (HP7's gen_port layout probes, copied:
the branch opt-ins + prerequisite includes + the class header + `sizeof(Class)`) alone, as alone.py does for whole headers.
vc: VC7.1 cl /Zs, catalog defaults (BASE_FLAGS + row_defines), FABLE_ROOT's rebuild/include = <inc_tree>; clang: gen_port's probe
flags. Writes one line per TU: name, PASS|FAIL, first 3 errors. Repo root, lane env, python3 -I -B. Writes only <out.tsv>."""
import sys, os, re, subprocess
inc, tud, out, mode = sys.argv[1:5]
tus = sorted(f[:-4] for f in os.listdir(tud) if f.endswith('.cpp'))
res = {}
if mode == 'vc':
    sys.path.insert(0, 'tools/decomp_pipeline')
    import verify_and_land as V
    e = V.env(); flags = list(V.BASE_FLAGS); flags += V.row_defines(flags)
    # Wine cl hangs on a hit #error (GOTCHAS line 2): a clang -E pre-pass (MSVC 13.10 mode) first; a TU it fails is not given to cl
    ok = []
    for t in tus:
        pp = subprocess.run(['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility',
                             '-fms-compatibility-version=13.10', '-w', '-Xclang', '-fno-wchar', '-D_USE_ANSI_CPP', '-I' + inc, '-isystem',
                             os.environ['S'] + '/wine/vc71/include', '-E', '-o', os.devnull, f'{tud}/{t}.cpp'], capture_output=True, text=True, errors='replace')
        herr = [l for l in pp.stderr.split('\n') if ' error: ' in l]
        if herr: res[t] = ['CPP_ERROR ' + herr[0]]
        else: ok.append(t)
    for k in range(0, len(ok), 60):
        ch = ok[k:k + 60]
        r = V.cl(['/nologo', '/Zs'] + flags + [f'{tud}/{t}.cpp' for t in ch], e)
        cur = None; errs = {t: [] for t in ch}
        for l in (r.stdout + r.stderr).split('\n'):
            s = l.strip()
            if s.endswith('.cpp') and s[:-4] in errs: cur = s[:-4]; continue
            if cur and re.search(r'\b(error|fatal error) C\d+', s): errs[cur].append(s)
        res.update(errs)
else:
    S = os.environ['S']
    for t in tus:
        r = subprocess.run(['clang', '-x', 'c++', '--target=i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility',
                            '-fms-compatibility-version=13.10', '-w', '-Xclang', '-fno-wchar', '-I' + inc, '-isystem',
                            S + '/wine/vc71/include', '-fsyntax-only', f'{tud}/{t}.cpp'], capture_output=True, text=True, errors='replace')
        res[t] = [l for l in r.stderr.split('\n') if ' error: ' in l]
def short(x):
    return re.sub(r'^.*?[\\/]include[\\/]', '', x)[:300]
with open(out, 'w') as f:
    f.write('tu\tverdict\tfirst_errors\n')
    for t in tus:
        e = res.get(t, [])
        f.write(f"{t}\t{'FAIL' if e else 'PASS'}\t{' || '.join(short(x) for x in e[:3]) or '-'}\n")
print('done', sum(1 for t in tus if res.get(t)), 'fail of', len(tus))
