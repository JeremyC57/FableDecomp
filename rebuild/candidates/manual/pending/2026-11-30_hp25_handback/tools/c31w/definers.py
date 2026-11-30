# definers.py <out.tsv> <rc json...>: landed rows that may define a symbol a row object defines (C31L). Per row and defined external symbol
# (code or data, not the row's leaf): a landed row whose self_symbols.tsv symbol is that name, or a landed row at a pk_all address of the copy.
# Run from the repo root with python3 -I.
import sys, json, collections
sys.path.insert(0, 'tools/decomp_pipeline'); out = sys.argv[1]; fs = sys.argv[2:]; sys.argv = ['x']
import naming_status as ns
ent = ns.landed_rows()
selfmap = collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 1 and q[1]: selfmap[q[1]].add(q[0].lower())
o = open(out, 'w'); o.write('row\tsymbol\trow_kind\tdefiner\twhy\n')
for f in fs:
    d = json.load(open(f)); a = d['addr']
    kinds = {x['symbol']: x['kind'] for x in d['defined']}
    pk = collections.defaultdict(set)
    for l in d['pk']:
        if l['address'] != '-' and l['address'] in ent: pk[l['symbol']].add(l['address'])
    for x in d['defined']:
        s = x['symbol']
        if x['leafsec'] or s == d['graded_symbol']: continue
        for t in sorted(selfmap.get(s, ())):
            if t != a and t in ent: o.write(f"{a}\t{s}\t{x['kind']}\t{t}\tself_symbols\n")
        for t in sorted(pk.get(s, ())):
            if t != a and t not in selfmap.get(s, ()): o.write(f"{a}\t{s}\t{x['kind']}\t{t}\tpk_addr\n")
o.close()
