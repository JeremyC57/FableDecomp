#!/usr/bin/env python3
"""shape480.py: classify every TRIAGE.tsv line by how the wrong spelling differs from the PDB spelling (llvm-undname + rebind443's
parse_dem): scope / name / params (per position, normalised) / return / const / access / storage / cc. -> work/shape.tsv
(caller target outcome shape detail)."""
import sys, os, re, csv, collections, subprocess
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, A + '/tools')
src = open(A + '/tools/rebind443.py').read()
ns = {}
ns.update(re=re, subprocess=subprocess); exec(compile(src[src.index('def undname'):src.index('ARGS =')], 'r443', 'exec'), ns)
undname, parse_dem, cty = ns['undname'], ns['parse_dem'], ns['cty']
rows = list(csv.DictReader(open(A + '/TRIAGE.tsv'), delimiter='\t'))
D = undname(sorted({r['wrong'] for r in rows} | {r['pdb'] for r in rows}))
out = []
for r in rows:
    s, P = r['wrong'], r['pdb']
    if P.startswith('??_7'): sh, det = 'vftable', ''
    elif P.startswith('??') or s.startswith('??'): sh, det = 'special', D.get(P, '')[:120]
    elif not P.startswith('?') or not s.startswith('?'): sh, det = 'data_or_c', ''
    else:
        a, b = parse_dem(D.get(s, '')) if D.get(s) else None, parse_dem(D.get(P, '')) if D.get(P) else None
        if not a or not b:
            sh, det = 'data' if (D.get(P, '').count('(') == 0) else 'unparsed', D.get(P, '')[:100]
        else:
            d = []
            if a['scope'] != b['scope']: d.append('scope')
            if a['name'] != b['name']: d.append('name')
            if len(a['params']) != len(b['params']): d.append('nparams')
            else:
                for i, (x, y) in enumerate(zip(a['params'], b['params'])):
                    if cty(x) != cty(y): d.append('p%d[%s->%s]' % (i, cty(x), cty(y)))
            if cty(a['ret']) != cty(b['ret']): d.append('ret[%s->%s]' % (cty(a['ret']), cty(b['ret'])))
            if a['const'] != b['const']: d.append('const')
            if a['access'] != b['access']: d.append('access[%s->%s]' % (a['access'], b['access']))
            if a['storage'] != b['storage']: d.append('storage[%s->%s]' % (a['storage'], b['storage']))
            if a['cc'] != b['cc']: d.append('cc')
            sh = '+'.join(x.split('[')[0] for x in d) or 'same?'; det = ' '.join(d)
    out.append((r['caller'], r['target'], r['outcome'], sh, det))
open(A + '/work/shape.tsv', 'w').write(''.join('\t'.join(x) + '\n' for x in out))
c = collections.Counter(x[3] for x in out)
for k, v in c.most_common(): print(v, k)
