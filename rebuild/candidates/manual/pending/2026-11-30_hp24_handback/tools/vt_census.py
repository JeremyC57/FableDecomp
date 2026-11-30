#!/usr/bin/env python3
"""vt_census.py <objdir> <addrs.txt> <out.tsv> [--append]: HP24 item 3, count only. For each landed row's census object <objdir>/<a>.obj, every
`??_7` (vftable) the object DEFINES (external, section > 0): its slot symbols from the section's DIR32 relocations (slot = (offset - value) / 4,
the same reader as vtslots.py / vt7.py, pk_all.coff), the retail vftable it matches and, per slot, the retail function address
(rebuild/manifest/rtti-vtables-full.tsv: vtable_va, slot -> func_va) and the reloc_bindings.tsv status of (slot symbol, that address):
  BOUND            a reloc_bindings line names the symbol at that address
  BOUND_ELSEWHERE  the symbol has reloc_bindings lines, none at that address (the addresses are listed)
  NO_LINE          no reloc_bindings line names the symbol
  NO_RETAIL_SLOT   the matched retail vftable has no such slot
  NO_VFTABLE       no retail vftable matched (columns retail address / status say so)
  NONE_DEFINED     (one line per object) the object defines no `??_7`
Vftable match: the reloc_bindings lines of the `??_7` symbol itself (the line witnessed by the row first, else a single target), else the
RTTI class of a primary `??_7<Class>6B@` by its demangled scope (unique primary vftable only). self_match: y when the slot symbol is the landed self of the retail address, n when that address is landed with another self, - when it is not landed (self_symbols.tsv, last line wins). Was: y when the slot symbol is the
landed self of the retail address (self_symbols.tsv, last line wins). No bytes are read from Fable.exe. Repo root, python3 -I -B."""
import sys, os, csv, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
od, af, out = sys.argv[1:4]; app = '--append' in sys.argv
rb = collections.defaultdict(set); rbw = collections.defaultdict(list)
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) >= 3: rb[f[0]].add(f[1].lower()); rbw[f[0]].append((f[1].lower(), f[2].lower()))
selfs = {}
for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): selfs[r['address'].lower()] = r['symbol']
vt = {}; prim = collections.defaultdict(set)
for r in csv.DictReader(open('rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    vt[(r['vtable_va'].lower(), int(r['slot']))] = r['func_va'].lower()
    if r['col_offset'] == '0': prim[r['class']].add(r['vtable_va'].lower())
def scope(sym):   # ??_7CDraw2DText@NPlayerGui@@6B@ -> NPlayerGui::CDraw2DText (plain nested names only)
    m = re.match(r'^\?\?_7(.+?)@@6B@$', sym)
    if not m or '?' in m.group(1) or '$' in m.group(1): return None
    return '::'.join(reversed(m.group(1).split('@')))
o = open(out, 'a' if app else 'w')
if not app: o.write('row\tvftable\tslot\tsymbol\tretail_address\ttable_status\tvftable_va\tvt_source\tself_match\tbound_at\n')
cnt = collections.Counter(); objs = defs = 0
for a in open(af).read().split():
    p = f'{od}/{a}.obj'
    if not os.path.exists(p): o.write(f'{a}\t-\t-\t-\t-\tNO_OBJECT\t-\t-\t-\t-\n'); cnt['NO_OBJECT'] += 1; continue
    objs += 1
    try: syms, secs, raw, relocs = K.coff(p)
    except Exception as e: o.write(f'{a}\t-\t-\t-\t-\tREAD_FAIL\t-\t-\t-\t-\n'); cnt['READ_FAIL'] += 1; continue
    vts = [s for s in sorted(syms.values(), key=lambda s: s['name']) if s['sec'] > 0 and s['cls'] == 2 and s['name'].startswith('??_7')]
    if not vts: o.write(f'{a}\t-\t-\t-\t-\tNONE_DEFINED\t-\t-\t-\t-\n'); cnt['NONE_DEFINED'] += 1
    for s in vts:
        defs += 1; n = s['name']; va, src = None, '-'
        ws = [t for t, w in rbw.get(n, []) if w == a]
        if ws: va, src = ws[0], 'table_row'
        elif len(rb.get(n, ())) == 1: va, src = next(iter(rb[n])), 'table'
        else:
            c = scope(n)
            if c and len(prim.get(c, ())) == 1: va, src = next(iter(prim[c])), 'rtti_class'
        sl = {(off - s['val']) // 4: nm for off, nm, ty in relocs(s['sec']) if off >= s['val']}
        if not sl: o.write(f'{a}\t{n}\t-\t-\t-\tNO_SLOTS\t{va or "-"}\t{src}\t-\t-\n'); cnt['NO_SLOTS'] += 1
        for j in sorted(sl):
            sym = sl[j]
            if va is None: st, ra = 'NO_VFTABLE', '-'
            else:
                ra = vt.get((va, j))
                if ra is None: st, ra = 'NO_RETAIL_SLOT', '-'
                elif ra in rb.get(sym, ()): st = 'BOUND'
                elif sym in rb: st = 'BOUND_ELSEWHERE'
                else: st = 'NO_LINE'
            sm = '-' if ra in (None, '-') or ra not in selfs else ('y' if selfs[ra] == sym else 'n')
            ba = ','.join(sorted(rb[sym])[:6]) if st == 'BOUND_ELSEWHERE' else '-'
            o.write(f'{a}\t{n}\t{j}\t{sym}\t{ra}\t{st}\t{va or "-"}\t{src}\t{sm}\t{ba}\n'); cnt[st] += 1
print('objects', objs, 'vftables defined', defs, dict(cnt))
