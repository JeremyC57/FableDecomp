#!/usr/bin/env python3
"""link_all.py <tag> [extra link args...]: VC7.1 link.exe of every object in $LP/obj (one object per TU: thin rows were never
compiled; fat rows replace the parents they include) as /DLL /NOENTRY /NODEFAULTLIB /FORCE:MULTIPLE,UNRESOLVED /OPT:NOREF
/OPT:NOICF /MAP. Writes $LP/<tag>/link.log and link.map (the dll/lib/exp are deleted)."""
import sys, os, subprocess, time
ROOT = os.environ['FABLE_ROOT']; LP = os.environ['LP']
sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
os.environ['LANDVERIFY_WORK'] = LP + '/lvwork'
import verify_and_land as V
tag = sys.argv[1]; extra = sys.argv[2:]
out = f'{LP}/{tag}'; os.makedirs(out, exist_ok=True)
drop = set()
for l in open(f'{LP}/rows.tsv').read().splitlines()[1:]:
    a, kind, _, _, inc = l.split('\t')
    if kind == 'fat': drop.update(x for x in inc.split(',') if x)
objs = sorted(f for f in os.listdir(f'{LP}/obj') if f.endswith('.obj') and f[:-4] not in drop)
sel = os.environ.get('LINK_SUBSET')   # optional file of addresses to restrict to
if sel:
    keep = set(x.split()[0] for x in open(sel) if x.strip()); objs = [o for o in objs if o[:-4] in keep]
PATCH = f'{LP}/objpatch'   # build-only copies (005da680: its /EXPORT directive removed, so the link skips the import-library step)
def opath(o): return f'{PATCH}/{o}' if os.path.exists(f'{PATCH}/{o}') else f'{LP}/obj/{o}'
rsp = f'{out}/objs.rsp'
open(rsp, 'w').write('\n'.join('"%s"' % V.wpath(opath(o)) for o in objs) + '\n')
e = V.env(); e.pop('LINK', None)
args = ['/nologo', '/DLL', '/NOENTRY', '/NODEFAULTLIB', '/FORCE:MULTIPLE,UNRESOLVED', '/OPT:NOREF', '/OPT:NOICF', '/SAFESEH:NO',
        '/MAP:' + V.wpath(f'{out}/link.map'), '/out:' + V.wpath(f'{out}/link.dll'), '@' + V.wpath(rsp)] + extra
open(f'{out}/cmd.txt', 'w').write(' '.join(args) + '\n')
t0 = time.time()
r = subprocess.run(([V.WINE] if V.WINE else []) + [os.environ.get('LINKEXE', str(V.VC / 'bin' / 'link.exe'))] + args, capture_output=True, text=True, errors='replace', env=e, timeout=7000)
open(f'{out}/link.log', 'w').write((r.stdout or '') + (r.stderr or ''))
for x in ('.dll', '.lib', '.exp'):
    p = f'{out}/link{x}'
    if os.path.exists(p): os.unlink(p)
print(f'{len(objs)} objects (dropped {len(drop)} fat-row parents) rc={r.returncode} {time.time()-t0:.0f}s', flush=True)
