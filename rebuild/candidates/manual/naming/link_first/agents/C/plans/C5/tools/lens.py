import csv,collections,os
r=list(csv.DictReader(open(os.environ['S']+'/research/C5/tmp/SLOTTAB.tsv'),delimiter='\t'))
bt=collections.defaultdict(list)
for x in r: bt[x['table']].append(x)
g=collections.Counter()
for t,v in bt.items():
    n=len(v); pl=v[0]['pdb_len']; g[('len ok' if str(n) in pl.split('/') else 'len '+('none' if pl in('','0/0') else 'differs'))]+=1
    if str(n) not in pl.split('/') : print(t,n,pl,collections.Counter(x['relation'] for x in v))
print(g)
