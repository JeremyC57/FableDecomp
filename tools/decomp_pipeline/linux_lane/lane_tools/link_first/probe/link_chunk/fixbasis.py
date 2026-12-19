import csv, sys, os
LC = os.environ['LC']; log = open(LC + '/decisions/decisions_check.log').read().splitlines()
std = {l.split('\t')[2] for l in log if l.startswith('FAIL\tBASIS') and 'std / compiler name' in l}
rows = list(csv.DictReader(open(LC + '/decisions/PLAN.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)); n = 0
for r in rows:
    if r['address'] in std and r['basis'] == 'pdb': r['basis'] = 'std'; n += 1
cols = list(rows[0].keys())
with open(LC + '/decisions/PLAN.tsv', 'w') as f, open(LC + '/decisions/ALL.tsv', 'w') as g:
    f.write('\t'.join(cols) + '\n'); g.write('address\tnew_symbol\tbasis\tevidence\tlane\n')
    for r in rows: f.write('\t'.join(r[c] for c in cols) + '\n'); g.write('\t'.join(r[c] for c in ['address', 'new_symbol', 'basis', 'evidence', 'lane']) + '\n')
print('basis -> std:', n)
