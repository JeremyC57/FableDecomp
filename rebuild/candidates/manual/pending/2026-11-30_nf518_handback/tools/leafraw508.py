#!/usr/bin/env python3
"""leafraw508.py (NF508: a partial `// Leaf:` is completed from the tracker rec dump self_leaf (R507-4), and a selfren line is used
for the HEAD side only when its old symbol IS the row's HEAD self: a datum / callee rename in selfren.tsv (P3 / P4 form) is not a self).
leafraw506.py <b> [<b>...]: the leaf raw-equal gate (NF505 evidence LEAF_RAW_EQUAL.tsv, written by a script here). For each batch row
with both objects (HEAD work/wd_<b>h, new work/wd_<b>n): the section that defines the HEAD leaf (selfren old spelling for a self, else the
row's HEAD `// Leaf:`) and the section that defines the new `// Leaf:` are compared: section bytes equal, characteristics equal and the
relocation list (offset, type, symbol) equal once the old spellings are renamed (renames.tsv old -> new and EMBED_RENAMES.tsv derived
names). Prints and writes batches/<b>/evidence/LEAF_RAW_EQUAL.tsv (batch address leaf_raw detail). No bytes printed."""
import os, re, sys, csv
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A)
def leaf(p):
    m = re.search(r'^//\s*Leaf:\s*(\S+)', open(p, encoding='utf-8', errors='replace').read(), re.M); return m.group(1) if m else ''
def obj(d, a):
    p = f'{d}/{a[:2]}/{a[2:4]}/{a}/{a}.obj'; return p if os.path.exists(p) else None
def leafsec(p, sym):
    secs, sl = nf.coff(p)
    for i, nm, v, sec, t, scl in sl:
        if nm == sym and sec > 0: return secs[sec - 1]
    return None
import json
REC = json.load(open(f'{W}/work/trk_base0/rec.json'))
def full(a, l):
    s = (REC.get(a) or {}).get('self_leaf') or ''
    return l if l.startswith('?') and ('@@' in l) else (s if s and (s.startswith(l) or s.startswith('?' + l + '@') or s.startswith('??' + l)) else l)
for b in sys.argv[1:]:
    B = f'{W}/batches/{b}'; ren = {}
    for l in open(f'{B}/renames.tsv').read().splitlines():
        f = l.split('\t')
        if len(f) > 2: ren[f[1]] = f[2]
    if os.path.exists(f'{B}/EMBED_RENAMES.tsv'):
        for r in csv.DictReader(open(f'{B}/EMBED_RENAMES.tsv'), delimiter='\t'): ren[r['old_symbol']] = r['new_symbol']
    SR = {l.split('\t')[0]: l.split('\t')[1] for l in open(f'{B}/selfren.tsv').read().splitlines() if l.count('\t') >= 2} if os.path.exists(f'{B}/selfren.tsv') else {}
    out = []
    for a in open(f'{B}/rows.txt').read().split():
        oh, on = obj(f'{W}/work/wd_{b}h', a), obj(f'{W}/work/wd_{b}n', a)
        hl = full(a, leaf(f'{B}/orig/rows/{a}.cpp')); lh = SR.get(a) if SR.get(a) == hl or (SR.get(a) and SR.get(a) == (REC.get(a) or {}).get('self_leaf')) else hl
        ln = full(a, leaf(f'{B}/rows/{a}.cpp')) if leaf(f'{B}/rows/{a}.cpp') != leaf(f'{B}/orig/rows/{a}.cpp') or not SR.get(a) or lh == hl else leaf(f'{B}/rows/{a}.cpp')
        if leaf(f'{B}/rows/{a}.cpp') == leaf(f'{B}/orig/rows/{a}.cpp'): ln = hl
        if not (oh and on): out.append((b, a, 'NO_OBJ', '')); continue
        x, y = leafsec(oh, lh), leafsec(on, ln)
        if x is None or y is None: out.append((b, a, 'NO_LEAF', f'head={x is not None} new={y is not None}')); continue
        rx = [(o, ren.get(s, s), t) for o, s, t in x['rel']]; ry = list(y['rel'])
        ok = x['data'] == y['data'] and rx == ry and x['ch'] == y['ch']
        det = '' if ok else f"data_eq={x['data'] == y['data']} relocs_eq={rx == ry} ch_eq={x['ch'] == y['ch']}"
        out.append((b, a, 'RAW_EQUAL' if ok else 'DIFF', det))
    os.makedirs(f'{B}/evidence', exist_ok=True)
    with open(f'{B}/evidence/LEAF_RAW_EQUAL.tsv', 'w') as o:
        o.write('batch\taddress\tleaf_raw\tdetail\n' + ''.join('\t'.join(r) + '\n' for r in out))
    import collections; print(b, collections.Counter(r[2] for r in out))
