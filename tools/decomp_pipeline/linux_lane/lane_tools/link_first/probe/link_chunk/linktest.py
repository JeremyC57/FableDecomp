#!/usr/bin/env python3
"""linktest.py COPY SYMBOL KIND [COPY SYMBOL KIND ...]: rebuild the edited copy object (prove_d2's edit), then link it with the home
row's head object, no /FORCE:MULTIPLE (/DLL /NOENTRY /FORCE:UNRESOLVED), and report LNK2005 / LNK4006 lines for SYMBOL.
Also links the unedited copy (the before state). Env: FABLE_ROOT, LC."""
import os, sys, re, csv, subprocess, shutil
ROOT = os.environ['FABLE_ROOT']; LC = os.environ['LC']
sys.path.insert(0, ROOT + '/tools/decomp_pipeline'); sys.dont_write_bytecode = True
os.environ['LANDVERIFY_WORK'] = LC + '/lvwork'
import verify_and_land as V
sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5'); sys.path.insert(0, ROOT + '/tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/autoport')
os.environ.setdefault('FABLE_P5_WORK', LC + '/p5w'); import autoport as AP
ent = AP.CP.catalog(ROOT); rows = {r['addr']: r for r in csv.DictReader(open(LC + '/rows.tsv'), delimiter='\t')}
cop = {}
for r in csv.DictReader(open(LC + '/D2D3_COPIES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE): cop.setdefault((r['copy'], r['symbol']), r)
LINK = os.path.join(os.path.dirname(str(V.CL_EXE)), 'link.exe')
a = sys.argv[1:]
for i in range(0, len(a), 3):
    o, s, kind = a[i:i + 3]; r = cop[(o, s)]; home = r['home']
    d = '%s/lt/%s_%s' % (LC, o, kind); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    t = open(ROOT + '/rebuild/src/compiled/' + ent[o]['Source'], encoding='utf-8', errors='replace').read(); m = AP.mask(t)
    q = AP.parse_sym(s) if s.startswith('?') else None
    cls, name = (q['cls'].split('::')[-1], q['name']) if q else ('', re.sub(r'^[_@]|@\d+$', '', s))
    fd = AP.find_def(t, m, cls, name); lb, rb = fd['body']; st = fd['start']
    if kind == 'decl':
        head = t[st:lb].rstrip(); n = (t[:st] + t[rb + 1:]) if fd['qualified'] else (t[:st] + head + ';' + t[rb + 1:])
    elif kind == 'inline': n = t[:st] + 'inline ' + t[st:]
    else: n = t[:st] + 'static ' + t[st:]
    open(d + '/copy.cpp', 'w').write(V.vc71(n))
    V.use_toolset(rows[o]['toolset']); e = V.toolset_env(V.env())
    subprocess.run(([V.WINE] if V.WINE else []) + [str(V.CL_EXE), '/nologo', '/c'] + rows[o]['flags'].split() + ['/Fo' + V.wpath(d) + '\\', V.wpath(d + '/copy.cpp')], capture_output=True, text=True, env=e, cwd=d)
    shutil.copy('%s/obj/%s.obj' % (LC, home), d + '/home.obj'); shutil.copy('%s/obj/%s.obj' % (LC, o), d + '/before.obj')
    for tag, objs in (('before', ['home.obj', 'before.obj']), ('after', ['home.obj', 'copy.obj'])):
        if not os.path.exists(d + '/' + objs[1]): print(o, s[:60], kind, tag, 'NO_OBJECT'); continue
        p = subprocess.run(([V.WINE] if V.WINE else []) + [LINK, '/nologo', '/DLL', '/NOENTRY', '/NODEFAULTLIB', '/FORCE:UNRESOLVED', '/SAFESEH:NO', '/OUT:' + V.wpath(d + '/%s.dll' % tag)] + [V.wpath(d + '/' + x) for x in objs],
                           capture_output=True, text=True, errors='replace', env=e, cwd=d, timeout=600)
        hits = [l.strip() for l in p.stdout.splitlines() if ('LNK2005' in l or 'LNK4006' in l or 'LNK1169' in l) and (s in l or 'LNK1169' in l)]
        print('%s %s %s home %s %s: %s' % (o, s[:70], kind, home, tag, ('; '.join(h[:160] for h in hits)) if hits else 'no LNK2005 for the symbol (rc %d)' % p.returncode))
    shutil.rmtree(d, ignore_errors=True)
