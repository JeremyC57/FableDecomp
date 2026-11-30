#!/usr/bin/env python3
"""inherit527.py: NF527 item 1.5 (R525-3). For each of NF525's 64 inherited_slot pairs: (a) the exception check -- does a PDB name set
name the slot symbol AT the retail target? The three sets (egor_pdb_names.tsv, fablewin_pdb_names.tsv: address<TAB>name in their own
builds' address spaces; egod_carved_names.tsv: names only) carry no retail addresses, so the exact grep is `<target>\t<slot symbol>` on
the two addressed sets (expected 0 hits, stated before the run); (b) the routing: the derived class = the vftable's class (column
vftable_slot), its override's PDB name = the slot symbol re-qualified to the derived class (any access/virtual letter, same signature
tail) found in a PDB set, and whether engine/<Derived>.h (namespace class -> NS_Class.h) declares that member (text match of the
method name followed by `(` inside the file; ~ marks a destructor, matched as `~Name(`). Writes INHERITED_ROUTING.tsv."""
import re, os, collections
R = '/home/user/FableDecomp'; W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
names = collections.defaultdict(set); addrname = set()
for fn, lab in (('egor_pdb_names.tsv', 'egor'), ('fablewin_pdb_names.tsv', 'fablewin')):
    for l in open(f'{R}/ghidra_out/{fn}', encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) >= 2: names[q[1]].add(lab); addrname.add((q[0].lower(), q[1]))
for l in open(f'{R}/ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    if l.startswith('#'): continue
    names[l.split('\t')[0]].add('egod')
def split_qual(sym):
    # ?meth@A@B@@<rest> or ??_EA@B@@<rest>
    m = re.match(r'^(\?\?_[EG]|\?[A-Za-z_0-9]+@)((?:[A-Za-z_0-9]+@)+)@(.*)$', sym)
    return m.groups() if m else None
def vtclass(v):
    m = re.match(r'^\?\?_7((?:[A-Za-z_0-9]+@)+)@6', v)
    return m.group(1) if m else None
def hdr_of(qual):
    parts = qual.rstrip('@').split('@'); parts.reverse()      # B@A -> A::B ; mangled innermost first
    return '_'.join(parts) + '.h', parts[-1]
out = open(f'{W}/INHERITED_ROUTING.tsv', 'w')
out.write('target\tslot_symbol\tvftable_slot\texact_pdb_at_target\tderived_class\tderived_override_pdb\tpdb_sets\tderived_header\theader_declares\troute\n')
hits = 0; cnt = collections.Counter()
for l in open(f'{W}/work/PORT_SCREEN_nf525.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) < 12 or q[11] != 'inherited_slot': continue
    a, slot, vt = q[0], q[1], q[8]
    exact = 'y' if (a, slot) in addrname else 'n'; hits += exact == 'y'
    sq = split_qual(slot); dq = vtclass(vt)
    over = '-'; sets = '-'; hdr = '-'; decl = '-'; route = 'header_queue'
    if sq and dq:
        pre, bq, rest = sq
        if pre in ('??_E', '??_G'):
            cand = [f'??_E{dq}@{rest}', f'??_G{dq}@{rest}']
        else:
            tail = rest[1:] if len(rest) > 1 else rest
            cand = [n for n in [f'{pre}{dq}@{c}{tail}' for c in 'AEIMQUBFJNRV'] ]
        found = [c for c in cand if c in names]
        if found: over = found[0]; sets = ','.join(sorted(names[found[0]]))
        hn, cls = hdr_of(dq); hdr = hn; hp = f'{R}/rebuild/include/engine/{hn}'
        if os.path.exists(hp):
            txt = open(hp, encoding='utf-8', errors='replace').read()
            meth = ('~' + cls) if pre in ('??_E', '??_G') else pre[1:-1]
            decl = 'y' if re.search(re.escape(meth) + r'\s*\(', txt) else 'n'
        else: decl = 'no_header'
        if over != '-' and decl == 'y': route = 'naming'
        if bq == dq: route = 'same_class_multi_address'
    cnt[route] += 1
    out.write(f'{a}\t{slot}\t{vt}\t{exact}\t{dq}\t{over}\t{sets}\t{hdr}\t{decl}\t{route}\n')
print('exact PDB-at-target hits', hits, dict(cnt))
