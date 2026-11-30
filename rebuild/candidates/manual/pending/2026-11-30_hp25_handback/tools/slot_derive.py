#!/usr/bin/env python3
"""slot_derive.py <objdir> <outdir> [rec.json]: HP25 item 3, the `??_7` slot-derive pilot (count only; nothing lands). For every census object
<objdir>/<row>.obj (HP24's work/vtc/obj, HEAD sources of ~04:50-04:57), every `??_7` the object DEFINES whose vftable resolves through a
reloc_bindings `??_7` line (the line witnessed by the row, else the symbol's single target; RTTI-class-only matches are skipped), and every
slot of it (DIR32 relocations, (offset - value) / 4; the vt_census.py / vtslots.py reader): the candidate pair (slot symbol, retail function
at rtti-vtables-full.tsv (vtable_va, slot)), keyed (symbol, target) as apply_table keys it. Pairs reloc_bindings already records are
skipped (RECORDED). Each remaining distinct pair is classified against the target's landed self (the tracker rec dump's self_leaf, R507-4; self_symbols.tsv only without rec.json):
  SELF_SAME     the symbol is the landed self (unrecorded but consistent)
  NOT_LANDED    the target has no landed self
  A_PLACEHOLDER symbol differs; a placeholder virtual of a local model: a `?vNN@` / `?VirtualNN` / `?SlotNN` / `?v_<hex>` member, a
                `T` / `Base` / `_Retail` / `_Methods` / hex-suffixed stand-in class, or a class outside the vftable class's RTTI hierarchy
                (ghidra_out/rtti_bases.tsv), i.e. a row-local class: header debt, not a name fix
  B_NAME_FIX    symbol differs; class in the vftable class's hierarchy, real member name: a spelling difference (kinds: dtor_alias
                ??_E v ??_G of one class (VC7.1's weak alias); base_scope (a base class's member at the override's address: the model
                lacks the override); same_scope (same class and member, signature differs); other_member)
Writes <outdir>/SLOT_CANDIDATES.tsv (every distinct unrecorded pair, witness = first emitting row), <outdir>/SLOT_NAME_FIXES.tsv (group b),
<outdir>/slot_table_add.tsv (symbol target witness, every candidate pair, for the sandbox tracker) and prints the counts. No bytes.
Repo root, python3 -I -B."""
import sys, os, csv, re, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
od, out = sys.argv[1:3]; os.makedirs(out, exist_ok=True)
rb = collections.defaultdict(set); rbw = collections.defaultdict(list); rec = set()
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    f = l.split('\t')
    if len(f) >= 3: rb[f[0]].add(f[1].lower()); rbw[f[0]].append((f[1].lower(), f[2].lower())); rec.add((f[0], f[1].lower()))
selfs = {}
if len(sys.argv) > 3:   # R507-4: the landed self is the tracker's rec dump self_leaf (landed y), never self_symbols.tsv alone
    import json
    for t, r in json.load(open(sys.argv[3])).items():
        if r.get('landed') == 'y' and r.get('self_leaf'): selfs[t.lower()] = r['self_leaf']
else:
    for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t'): selfs[r['address'].lower()] = r['symbol']
vt = {}; vtcls = {}
for r in csv.DictReader(open('rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'):
    vt[(r['vtable_va'].lower(), int(r['slot']))] = r['func_va'].lower(); vtcls[r['vtable_va'].lower()] = r['class']
bases = {}
for r in csv.DictReader(open('ghidra_out/rtti_bases.tsv'), delimiter='\t'):
    bases[r['class']] = set(x.split('@')[0] for x in (r['all'] or '').split(';') if x)
pdb = set()
for p, col in (('ghidra_out/egor_pdb_names.tsv', 1), ('ghidra_out/fablewin_pdb_names.tsv', 1), ('ghidra_out/egod_carved_names.tsv', 0)):
    for l in open(p, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > col: pdb.add(q[col])
def scope(sym):
    """(class, member, kind) of a plain `?member@Class@NS@@...` / `??_X Class@NS@@...` / `??1Class@@...` symbol; None when templated."""
    m = re.match(r'^\?\?(_[EG]|1)(.+?)@@', sym)
    if m:
        if '?' in m.group(2) or '$' in m.group(2): return None
        return ('::'.join(reversed(m.group(2).split('@'))), m.group(1), 'dtor')
    m = re.match(r'^\?([A-Za-z_]\w*)@(.+?)@@', sym)
    if not m or '?' in m.group(2) or '$' in m.group(2): return None
    return ('::'.join(reversed(m.group(2).split('@'))), m.group(1), 'member')
PH_MEMBER = re.compile(r'^(v\d+|s\d+|v_[0-9a-fA-F]+|[Vv]irtual\w*\d+\w*|[Ss]lot\d+\w*|vf\d+|vfunc\w*|Unknown\w*|Fn_?[0-9a-fA-F]{6,8}|\w*_[0-9a-fA-F]{8})$')
PH_CLASS = re.compile(r'(^|::)(T|Base|Self|Impl)$|_Retail$|_Methods$|_[0-9a-fA-F]{8}$|Stub$|Local$|Runtime$|^\?A0x')
def in_hier(c, vc):
    if c is None or vc is None: return False
    return c == vc or c in bases.get(vc, set())
pairs = {}; cnt = collections.Counter(); per_slot = collections.Counter(); objs = vts = 0
for fn in sorted(os.listdir(od)):
    if not fn.endswith('.obj'): continue
    a = fn[:-4].lower(); p = os.path.join(od, fn); objs += 1
    try: syms, secs, raw, relocs = K.coff(p)
    except Exception: cnt['READ_FAIL'] += 1; continue
    for s in sorted(syms.values(), key=lambda s: s['name']):
        if not (s['sec'] > 0 and s['cls'] == 2 and s['name'].startswith('??_7')): continue
        n = s['name']; ws = [t for t, w in rbw.get(n, []) if w == a]
        if ws: va = ws[0]
        elif len(rb.get(n, ())) == 1: va = next(iter(rb[n]))
        else: per_slot['vftable_not_via_table'] += 1; continue
        vts += 1; vc = vtcls.get(va)
        sl = {(off - s['val']) // 4: nm for off, nm, ty in relocs(s['sec']) if off >= s['val']}
        for j in sorted(sl):
            sym = sl[j]; ra = vt.get((va, j))
            if ra is None: per_slot['NO_RETAIL_SLOT'] += 1; continue
            if (sym, ra) in rec: per_slot['RECORDED'] += 1; continue
            per_slot['CANDIDATE_SLOT'] += 1
            if (sym, ra) not in pairs: pairs[(sym, ra)] = (a, n, j, va, vc)
rows = []
for (sym, ra), (a, n, j, va, vc) in sorted(pairs.items(), key=lambda x: (x[0][1], x[0][0])):
    me = selfs.get(ra)
    if me is None: g, kind = 'NOT_LANDED', '-'
    elif me == sym: g, kind = 'SELF_SAME', '-'
    else:
        sc = scope(sym); ms = scope(me)
        uq = lambda x: (x or '').split('::')[-1]
        hier = {uq(vc)} | {uq(b) for b in bases.get(vc, set())} if vc else set()
        if sym == '__purecall': g, kind = 'A_PLACEHOLDER', 'purecall_local_model'
        elif sc is None:
            mm = re.match(r'^\?(\w+)@', sym); mem = mm.group(1) if mm else None
            g, kind = ('B_NAME_FIX', 'templated_same_member') if (mem and ms and ms[1] == mem) else ('A_PLACEHOLDER', 'templated_or_unparsed_symbol')
        else:
            c, mem, k = sc
            if PH_MEMBER.match(mem or '') or PH_CLASS.search(c or ''): g, kind = 'A_PLACEHOLDER', 'placeholder_name'
            elif uq(c) not in hier: g, kind = 'A_PLACEHOLDER', 'class_outside_rtti_hierarchy'
            else:
                g = 'B_NAME_FIX'
                if c != vc and c not in bases.get(vc, set()): kind = 'namespace_scope'
                elif k == 'dtor' and ms and ms[2] == 'dtor' and ms[0] == c and {mem, ms[1]} == {'_E', '_G'}: kind = 'dtor_alias'
                elif ms and ms[1] == mem and ms[0] != c: kind = 'base_scope' if c in bases.get(ms[0], set()) else 'other_scope'
                elif ms and ms[1] == mem and ms[0] == c: kind = 'same_scope'
                else: kind = 'other_member'
    cnt[g] += 1; cnt[g + ':' + kind] += 1
    rows.append((sym, ra, a, n, str(j), va, vc or '-', me or '-', g, kind, 'y' if sym in pdb else 'n', 'y' if (me or '') in pdb else 'n'))
hdr = 'symbol\ttarget\twitness\tvftable\tslot\tvftable_va\tvftable_class\ttarget_self\tgroup\tkind\tsymbol_in_pdb\tself_in_pdb\n'
open(out + '/SLOT_CANDIDATES.tsv', 'w').write(hdr + ''.join('\t'.join(r) + '\n' for r in rows))
open(out + '/SLOT_NAME_FIXES.tsv', 'w').write(hdr + ''.join('\t'.join(r) + '\n' for r in rows if r[8] == 'B_NAME_FIX'))
open(out + '/slot_table_add.tsv', 'w').write('symbol\ttarget\twitness\n' + ''.join(f'{r[0]}\t{r[1]}\t{r[2]}\n' for r in rows))
print('objects', objs, 'vftables via a table line', vts, dict(per_slot))
print('distinct candidate pairs', len(rows), dict(sorted(cnt.items())))
