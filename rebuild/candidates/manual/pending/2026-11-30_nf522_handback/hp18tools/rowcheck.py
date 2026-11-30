#!/usr/bin/env python3
"""rowcheck.py <out.json> <addr> <obj> <leaf> <length>: object-level gates for one graded row object (C31L).
  graded symbol (the grader's obj_text choice) == leaf; relocation pairs (reloc_identity.check: symbol -> retail target, no bytes);
  external definitions (code + data) with their COMDAT kind; undefined externals; pk_all lines (every other function copy v retail);
  vftables: object slot count v the retail table (consecutive .text pointers after the COL dword) at the bound address;
  strong duplicates: every strong external definition (not the leaf's own section) against self_symbols.tsv (a landed row grades it),
  reloc_bindings.tsv targets that are landed row addresses, and pk_all addresses that are landed rows.
Writes <out.json> (symbols, verdicts, addresses; no retail or object bytes). Run from the repo root with python3 -I -B, lane env sourced."""
import sys, os, json, struct, re, collections, contextlib, io
out, addr, obj, leaf, length = sys.argv[1:6]; length = int(length)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pk_all as K
V, R = K.V, K.R
sys.path.insert(0, 'tools/decomp_pipeline')
argv0 = sys.argv; sys.argv = ['x']
import naming_status as ns
sys.argv = argv0
ent = ns.landed_rows()
res = dict(addr=addr, leaf=leaf)
with contextlib.redirect_stderr(io.StringIO()) as er:
    built, sec, gsym = V.obj_text(obj, leaf)
res['graded_symbol'] = gsym; res['graded_is_leaf'] = (gsym == leaf); res['graded_len'] = len(built)
retail = K.rd(int(addr, 16), length)
hard, warn, pairs = R.check(K.ROOT, V.OBJDUMP, obj, gsym, addr, retail, built=built)
res['reloc_hard'] = hard; res['reloc_warn'] = warn
res['relpairs'] = sorted({(s, '%08x' % t) for _, _, s, t in pairs})
syms, secs, raw, relocs = K.coff(obj)
fns = K.functions(syms, secs)
leafsec = fns[gsym][0] if gsym in fns else None
defs = []; undef = set()
for s in syms.values():
    if s['cls'] != 2: continue
    if s['sec'] == 0: undef.add(s['name']); continue
    if s['sec'] < 0: continue
    sc = secs[s['sec']]
    code = bool(sc['flags'] & K.IMAGE_SCN_CNT_CODE)
    defs.append(dict(symbol=s['name'], kind=K.kind_of(secs, s['sec'], 2), code=code, section=sc['name'], leafsec=(s['sec'] == leafsec),
                     size=sc['size']))
res['defined'] = defs; res['undefined'] = sorted(undef)
pk = K.check(obj, addr, leaf=leaf, row_length=length)
res['pk_leaf_ok'] = pk['leaf_ok']; res['pk_note'] = pk['leaf_note']; res['pk'] = pk['lines']
# vftables
exe_d, base, xs = K.exe()
pe = struct.unpack_from('<I', exe_d, 0x3c)[0]
def is_text(v):
    rva = v - base
    for s, sz, rp, rs in xs[:1]:
        return s <= rva < s + sz
    return False
bt, ct, cat = K.tables()
tgt = dict((s, int(t, 16)) for s, t in res['relpairs'])
selfmap0 = collections.defaultdict(set)
for l_ in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q_ = l_.split('\t')
    if len(q_) > 1 and q_[1]: selfmap0[q_[1]].add(q_[0].lower())
catname = {}
for l_ in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace'):
    q_ = l_.split('\t')
    if len(q_) > 2: catname[q_[0].lower()] = q_[1]
vtstarts = sorted({x for s_, ts_ in bt.items() if s_.startswith('??_7') for x in ts_})
vt = []
for d in defs:
    if not d['symbol'].startswith('??_7'): continue
    slots = d['size'] // 4
    t = tgt.get(d['symbol']) or (sorted(bt.get(d['symbol'], ()))[0] if bt.get(d['symbol']) else None)
    secno = next(s['sec'] for s in syms.values() if s['name'] == d['symbol'] and s['sec'] > 0)
    slot_syms = {o // 4: n_ for o, n_, ty in relocs(secno)}
    how = 'bound'
    if t is None and gsym in slot_syms.values():
        k = [i for i, n_ in slot_syms.items() if n_ == gsym][0]
        want = struct.pack('<I', int(addr, 16)); hits = []
        for s_, sz_, rp_, rs_ in xs[1:]:
            blob = exe_d[rp_:rp_ + rs_]; o_ = blob.find(want)
            while o_ >= 0:
                if o_ % 4 == 0: hits.append(base + s_ + o_ - 4 * k)
                o_ = blob.find(want, o_ + 1)
        if len(hits) == 1: t = hits[0]; how = 'leaf_slot_search(slot %d)' % k
        elif hits: how = 'leaf_slot_search_ambiguous(%d)' % len(hits)
    if t is None: vt.append(dict(symbol=d['symbol'], obj_slots=slots, retail='-', how=how, verdict='NOADDR')); continue
    known = {}
    for i, n_ in slot_syms.items():
        a_ = tgt.get(n_) or (next(iter(bt[n_])) if len(bt.get(n_, ())) == 1 else None) or (int(next(iter(selfmap0[n_])), 16) if len(selfmap0.get(n_, ())) == 1 else None)
        if n_ == gsym: a_ = int(addr, 16)
        if a_ is not None: known[i] = a_
    slot_cmp = {}
    for i, a_ in known.items():
        w_ = K.rd(t + 4 * i, 4); slot_cmp[i] = 'EQ' if w_ and struct.unpack_from('<I', w_)[0] == a_ else 'NEQ'
    n = 0
    nxt = min([x for x in vtstarts if x > t] or [t + 4 * 4096])
    while n < 4096 and t + 4 * n < nxt:
        w = K.rd(t + 4 * n, 4)
        if w is None or not is_text(struct.unpack_from('<I', w)[0]): break
        n += 1
    stop = 'next_bound_vftable' if t + 4 * n >= nxt else 'non_code_dword'
    cls = re.match(r'\?\?_7(\?\$)?([A-Za-z_0-9]+)@', d['symbol']); cls = cls.group(2) if cls else '?'
    verdict = 'OK'; nextname = ''
    if slots < n:
        w = K.rd(t + 4 * slots, 4); nt = '%08x' % struct.unpack_from('<I', w)[0]; nextname = catname.get(nt, '')
        if not nextname: verdict = 'UNSURE(next slot target uncatalogued)'
        elif (cls + '::') in nextname or (cls + '<') in nextname: verdict = 'SHORT'
        else: verdict = 'OK(next dword is another class: adjacent tables, no RTTI)'
    if any(v_ == 'NEQ' for v_ in slot_cmp.values()): verdict = 'SLOT_NEQ ' + verdict
    vt.append(dict(symbol=d['symbol'], address='%08x' % t, how=how, obj_slots=slots, retail_run=n, stop=stop, next_slot_name=nextname[:80],
                   slots_checked=len(slot_cmp), slots_neq=sorted(i for i, v_ in slot_cmp.items() if v_ == 'NEQ'), verdict=verdict))
res['vftables'] = vt
# strong duplicates
selfmap = collections.defaultdict(set)
for a_, s_ in ((l.split('\t')[0].lower(), l.split('\t')[1]) for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:] if l.count('\t') >= 1):
    if s_: selfmap[s_].add(a_)
pkaddr = collections.defaultdict(set)
for l in pk['lines']:
    if l['address'] != '-': pkaddr[l['symbol']].add(l['address'])
dups = []
for d in defs:
    if d['kind'] not in ('strong',) or d['leafsec']: continue
    s = d['symbol']
    if s.startswith(('??_C@', '$SG', '__real@', '??_R')): continue
    hits = set()
    for a_ in selfmap.get(s, ()):
        if a_ != addr: hits.add(('self_symbols', a_))
    for t in bt.get(s, ()):
        if '%08x' % t in ent and '%08x' % t != addr: hits.add(('bindings_target_landed', '%08x' % t))
    for t in pkaddr.get(s, ()):
        if t in ent and t != addr: hits.add(('pk_addr_landed', t))
    if s in tgt and '%08x' % tgt[s] in ent: hits.add(('leaf_reloc_target_landed', '%08x' % tgt[s]))
    dups.append(dict(symbol=s, code=d['code'], hits=sorted(hits)))
res['strong_defs'] = dups
json.dump(res, open(out, 'w'), indent=1)
pkc = collections.Counter(l['verdict'] for l in pk['lines'])
neq = sorted({l['symbol'] for l in pk['lines'] if l['verdict'].startswith('NEQ')})
print(addr, 'graded_is_leaf', res['graded_is_leaf'], 'hard', len(hard), 'pk', dict(pkc), 'NEQ', neq[:6], 'vt', [(v['symbol'][:40], v['verdict']) for v in vt],
      'strong_dup', [(d['symbol'][:60], d['hits']) for d in dups if d['hits']])
