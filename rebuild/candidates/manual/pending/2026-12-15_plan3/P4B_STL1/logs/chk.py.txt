#!/usr/bin/env python3
# chk.py ROWS.tsv SRCROOT OBJDIR : compile each row source (SRCROOT/<Source>) with cc.py; report whether the canonical spelling is defined
# (self rows) or referenced/defined (binder rows) in the object, and the near-miss symbols of the same member.
import csv, os, subprocess, sys, re
sys.path.insert(0, 'tools/decomp_pipeline/linux_lane/lane_tools/pk_all'); sys.dont_write_bytecode = True
import pk_all as PK
rows = list(csv.DictReader(open(sys.argv[1]), delimiter='\t')); root, od = sys.argv[2], sys.argv[3]; os.makedirs(od, exist_ok=True)
only = set(sys.argv[4:])
for r in rows:
    if only and r['row'] not in only: continue
    o = os.path.join(od, r['row'] + '.obj')
    if os.path.exists(o): os.remove(o)
    p = subprocess.run([sys.executable, '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', os.path.join(root, r['source']), o], capture_output=True, text=True)
    if not os.path.exists(o):
        err = [l for l in (p.stdout + p.stderr).splitlines() if 'error' in l][:2]; print(r['target'], r['row'], 'COMPILE_FAIL', ' | '.join(err)[:300]); continue
    syms, secs, raw, relocs = PK.coff(o)
    names = {s['name']: s['sec'] for s in syms.values()}
    c = r['canonical']; mem = re.match(r'\?\??\$?([A-Za-z_]+)', c.replace('??$', '?')).group(1)
    st = 'DEF' if names.get(c, 0) > 0 else ('REF' if c in names else 'ABSENT')
    near = sorted(n for n in names if ('@' + mem + '@') in ('@' + n.replace('??$', '?')[1:]) and n != c and ('_Rb_tree' in n))
    print(r['target'], r['row'], r['kinds'], 'canonical', st, '| near:', ' ; '.join(n[:140] + ('[D]' if names[n] > 0 else '[R]') for n in near)[:600])
