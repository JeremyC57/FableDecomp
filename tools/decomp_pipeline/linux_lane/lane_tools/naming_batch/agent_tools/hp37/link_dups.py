#!/usr/bin/env python3
"""link_dups.py <outdir> <tag> <objs...> [-- <objs...>]: VC7.1 link.exe /DLL /NOENTRY /FORCE /NODEFAULTLIB /OPT:NOREF /OPT:NOICF of each object
set (after nf490/link377.py), through a response file. Prints, per set, the duplicate-definition lines (LNK2005 / LNK4006) as symbol + the
two objects, and for two sets the duplicates the second set adds. Writes <outdir>/<tag>_<k>.{rsp,log,map}. Run from the repo root,
lane env sourced, python3 -I -B."""
import sys, os, re, subprocess
sys.path.insert(0, 'tools/decomp_pipeline')
import verify_and_land as V
from pathlib import Path
outd, tag = sys.argv[1], sys.argv[2]; rest = sys.argv[3:]
sets = [rest[:rest.index('--')], rest[rest.index('--') + 1:]] if '--' in rest else [rest]
e = V.env(); e.pop('LINK', None)
res = []
for k, objs in enumerate(sets):
    base = Path(outd) / f'{tag}_{k}'
    rsp = Path(str(base) + '.rsp'); rsp.write_text('\n'.join('"%s"' % V.wpath(o) for o in objs) + '\n')
    try:
        r = subprocess.run(([V.WINE] if V.WINE else []) + [str(V.VC / 'bin' / 'link.exe')] + V.tool_args(['/nologo', '/DLL', '/NOENTRY', '/FORCE', '/NODEFAULTLIB',
                           '/OPT:NOREF', '/OPT:NOICF', '/MAP:' + V.wpath(str(base) + '.map'), '/out:' + V.wpath(str(base) + '.dll'), '@' + V.wpath(str(rsp))]),
                           capture_output=True, text=True, errors='replace', env=e, timeout=850)
        t = (r.stdout or '') + (r.stderr or '')
    except subprocess.TimeoutExpired:
        t = 'LINK_TIMEOUT'
    open(str(base) + '.log', 'w').write(t)
    d = set()
    for l in t.splitlines():
        if 'LNK2005' in l or 'LNK4006' in l:
            m = re.search(r'(LNK2005|LNK4006): (?:"[^"]*" \()?(\S+?)\)? already defined in (\S+)', l)
            d.add((m.group(2), os.path.basename(l.split(' : ')[0].strip()), m.group(3)) if m else (l.strip()[-200:], '', ''))
    res.append(d)
    print(f'## set {k}: {len(objs)} objects, duplicates {len(d)}', 'LINK_TIMEOUT' if t == 'LINK_TIMEOUT' else '')
    for x in sorted(d): print('  DUP', *x)
if len(res) == 2:
    syms0 = {x[0] for x in res[0]}
    add = sorted(x for x in res[1] if x[0] not in syms0)
    print(f'## added by set 1: {len(add)}')
    for x in add: print('  NEWDUP', *x)
