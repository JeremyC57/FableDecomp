#!/usr/bin/env python3
"""g_tables.py : GEN4 pool 2 of EXTRA_RULES 443fa539d0. Deleting-destructor rows that sit only in RTTI-less tables: per holding vtable,
does a landed row or census symbol name the vtable's class (a ctor / dtor that stores it, or a ??_7 spelling bound to it)? Named or
ambiguous -> agent; otherwise generatable with the vtable cited. Writes G_TABLES.tsv (address self vtables namers verdict)."""
import os, csv, pickle, re, json, collections
S = os.environ['S']; G = S + '/gen4'
I = pickle.load(open(G + '/idx_new/idx.pkl', 'rb')); vts = I['vtstores']
trk = json.load(open(G + '/rec.json'))
ent, rec, rev, st = pickle.load(open(G + '/so/cidx.pkl', 'rb'))
STANDIN = re.compile(r'(^|[^A-Za-z])(T|S|C|Row[0-9a-f]{8}|\w*_[0-9a-f]{8})$')
def cls_of(sym):
    m = re.match(r'^\?\?[01]\??\$?([A-Za-z_]\w*)@', sym) or re.match(r'^\?\?_7([A-Za-z_]\w*)@', sym)
    return m.group(1) if m else ''
out = []; c = collections.Counter()
for t in ('c4/t2', 'v4/t2'):
    for r in csv.DictReader(open(G + '/' + t + '/G_VTABLES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        if not r['vftable_slots'] or r['rtti_classes']: continue
        vtl = sorted({x.split('[')[0] for x in r['vftable_slots'].split(';') if x})
        namers = []
        for vt in vtl:
            v = int(vt, 16)
            for f in vts.get(v, []):
                a = '%08x' % f; s = (rec.get(a) or {}).get('self', ''); k = cls_of(s)
                if k and not STANDIN.search(k): namers.append('%s stores %s: %s' % (a, vt, s[:70]))
            for b, s in rev.get(vt, []):
                if s.startswith('??_7'):
                    k = cls_of(s)
                    if k and not STANDIN.search(k): namers.append('%s binds %s' % (b, s[:70]))
        verdict = 'agent: vtable class named' if namers else ('agent: several vtables' if len(vtl) > 1 else 'generate')
        c[verdict] += 1
        out.append([r['address'], r['self'], ';'.join(vtl), ' | '.join(namers)[:400], verdict])
with open(G + '/G_TABLES.tsv', 'w') as f:
    f.write('address\tself\tvtables\tnamers\tverdict\n'); f.write(''.join('\t'.join(x) + '\n' for x in out))
print(dict(c))
