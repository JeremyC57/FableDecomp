import csv,glob,collections,hashlib,os,sys
S=os.environ['S']
P='rebuild/candidates/manual/naming/plan5/'
own={}
for f in glob.glob(P+'assign/*/*.tsv'):
    lane=f.split('/')[-2]
    try:
        for r in csv.DictReader(open(f),delimiter='\t'):
            if 'address' in r and r.get('unit'): own[r['address']]=(lane,r['unit'],r.get('family',''))
    except Exception: pass
op={r['target']:r for r in csv.DictReader(open(S+'/p4b/open_now/OPEN.tsv'),delimiter='\t')}
res=set(l.split('\t')[0].lower() for l in open(P+'RESERVED.tsv'))
shared={}
for r in csv.DictReader(open(P+'SHARED_ROWS.tsv'),delimiter='\t'):
    k=list(r.values())[0]; shared[k]=r
rows=[]
for p in ('PILOT_CGROUPS.part1.tsv','PILOT_CGROUPS.part2.tsv'):
    rows+=list(csv.DictReader(open(P+'assign/b/'+p),delimiter='\t'))
out=open(S+'/p4b/r22/scope.tsv','w')
for r in rows:
    a=r['address']
    if a not in op: continue
    tr=[x for x in r['rows_touched'].split(',') if x]
    bind=[x for x in tr if x!=a]
    bl=['%s:%s:%s:%s'%(b,own.get(b,('?','?',''))[0],own.get(b,('?','?',''))[1],'open' if b in op else 'closed') for b in bind]
    out.write('\t'.join([r['unit'],a,r['family'],r['side'],r['t3'],'R' if a in res else '','S' if a in shared else '',';'.join(bl)])+'\n')
