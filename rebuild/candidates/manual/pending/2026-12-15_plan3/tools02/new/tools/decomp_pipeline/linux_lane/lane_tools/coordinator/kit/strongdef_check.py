#!/usr/bin/env python3
"""strongdef_check.py KIT OUT ROWS... (tools02 G1, step 6b of kit/land_check.sh): the cheap LNK2005 pre-check before the full link.

For each row object of the kit (OUT/lv/<a>/<a>.obj; owners also have their HEAD object OUT/own_head/<a>.obj), list the external symbols it
DEFINES and intersect them with the selves of the other landed rows (rebuild/oracles/self_symbols.tsv). Only the rows hit are compiled (catalog
flags, OUT/sd/), and a hit is a clash when the two definitions cannot coexist in one link: at least one of them is a strong (non-COMDAT)
definition (a plain section, or a COMDAT of selection 1, no duplicates). A clash the owner's HEAD object already had, or that an Option S thin
row's landed parent unit carries, is HEAD's debt; a clash with a row the kit lists in DEFINERS.txt / OWNER_DEFINERS.txt is left to the full
link of step 7 / 7b, which compares it with the definers' own link (PLAN3 section 8's ConvertVector / C3DAnimationInterpolator debts read so
in r20). Any other clash, with a landed owner the kit did not declare, stops the run before step 7.
Rows of the kit itself, and an Option S thin row's parent (the same translation unit), are not compared with each other.
Origin: giving a local class its RTTI name exposed a constructor that retail inlines while a landed owner defines it strongly out of line
(0x00848DB0 CModeSleepBed against 0x0084B7C0, S2_01)."""
import csv, os, re, struct, subprocess, sys
CO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, CO); sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from objeq_rename import coff
COMDAT = 0x1000
kit, out, rows = sys.argv[1], sys.argv[2], [a.lower() for a in sys.argv[3:]]
def catalog():
    ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
        kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
        if 'Address' in kv: ent[kv['Address'].lower()] = kv
    return ent
def selections(path):
    """{section number: COMDAT selection} from the section symbols' aux records (1 = no duplicates, 2 = any, ...)"""
    d = open(path, 'rb').read(); _, nsec, _, symp, nsym, _, _ = struct.unpack_from('<HHIIIHH', d, 0); out = {}; i = 0
    while i < nsym:
        o = symp + i * 18; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if cls == 3 and naux == 1 and val == 0 and sec > 0:
            out.setdefault(sec, d[o + 18 + 14])   # aux: length 4, relocs 2, lines 2, checksum 4, number 2, selection 1
        i += 1 + naux
    return out
def defs(path):
    """{symbol: 'strong' | 'pickany'}: a definition in a plain section, or in a COMDAT whose selection is 1 (no duplicates: VC7.1 puts every
    out-of-line function in one), is strong; a COMDAT of any other selection (2 any, an inline or template instance) is pick-any"""
    secs, syms = coff(path); sel = selections(path); d = {}
    for s in syms.values():
        if s['sec'] > 0 and s['cls'] == 2 and not s['name'].startswith(('$', '.')):
            c = secs[s['sec'] - 1]['ch'] & COMDAT
            d[s['name']] = 'pickany' if (c and sel.get(s['sec'], 2) != 1) else 'strong'
    return d
selfof = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2 and q[1] and q[2] in ('MATCH', 'RELOCATION_MATCH'): selfof.setdefault(q[1], set()).add(q[0].lower())
par = {}
p = os.path.join(kit, 'OPTION_S.tsv')
if os.path.exists(p):
    for r in csv.DictReader(open(p), delimiter='\t'): par[r['thin'].lower()] = r['parent'].lower()
kitrows = set(rows) | set(par.values())
linked = set()
for fn in ('DEFINERS.txt', 'OWNER_DEFINERS.txt'):
    p = os.path.join(kit, fn)
    if os.path.exists(p): linked |= {x.lower() for x in open(p).read().split()}
newrows = set()
p = os.path.join(kit, 'NEW_ROWS.tsv')
if os.path.exists(p): newrows = {l.split('\t')[0].lower() for l in open(p).read().splitlines()[1:] if l.strip()}
ent = catalog(); os.makedirs(os.path.join(out, 'sd'), exist_ok=True)
cache = {}
def other_defs(x):
    if x not in cache:
        o = os.path.join(out, 'sd', x + '.obj'); kv = ent.get(x)
        if kv and not os.path.exists(o):
            fl = [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
            subprocess.run(['python3', '-I', 'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py', 'rebuild/src/compiled/' + kv['Source'], o] + fl, capture_output=True)
        cache[x] = defs(o) if os.path.exists(o) else None
    return cache[x]
stops, debt, inlink, checked = [], [], [], 0
for a in rows:
    o = os.path.join(out, 'lv', a[:2], a[2:4], a, a + '.obj')
    if not os.path.exists(o): print('no object', a); sys.exit(1)
    d = defs(o); h = os.path.join(out, 'own_head', a + '.obj'); hd = defs(h) if os.path.exists(h) else {}
    for sym, kind in sorted(d.items()):
        for x in sorted(selfof.get(sym, set()) - kitrows - {a, par.get(a, '')}):
            checked += 1; od = other_defs(x)
            if od is None: stops.append('%s: %s is the self of 0x%s, which does not compile here' % (a, sym[:90], x.upper())); continue
            k2 = od.get(sym)
            if not k2 or (kind == 'pickany' and k2 == 'pickany'): continue
            line = '%s (%s) v 0x%s (%s): %s' % (a, kind, x.upper(), k2, sym[:110])
            if sym in hd and not (hd[sym] == 'pickany' and k2 == 'pickany'): debt.append(line)          # the owner's HEAD object had it
            elif a in par and par[a] not in newrows and par[a] not in rows: debt.append(line + ' [the landed parent unit 0x%s carries it]' % par[a].upper())
            elif x in linked: inlink.append(line)                                                        # step 7 / 7b link with 0x<x>
            else: stops.append(line)
with open(os.path.join(out, 'STRONGDEF.txt'), 'w') as f:
    for s in stops: f.write('CLASH\t' + s + '\n')
    for s in debt: f.write('HEAD\t' + s + '\n')
    for s in inlink: f.write('LINKED\t' + s + '\n')
print('strong-definition pre-check: %d row objects, %d self hits compiled, %d clashes, %d HEAD debt, %d with a declared definer (judged by the link) (STRONGDEF.txt)' % (len(rows), checked, len(stops), len(debt), len(inlink)))
if stops: print(*stops[:20], sep='\n'); sys.exit(1)
