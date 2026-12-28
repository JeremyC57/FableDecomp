"""mkb.py [all] : makes batches in/Mxx.tsv from the rows that mech.py finished and did not cure (order of mech/order.txt); a rest under 30 rows waits, unless `all`"""
import json,collections,os,sys
CP='/tmp/claude-0/s/912842151751/scratchpad/tmp1/cp/';R=collections.defaultdict(list)
for l in open(CP+'ALL_WRONG.tsv'):R[l.split('\t')[0]].append(l)
D={}
for l in open(CP+'mech/a/result.jsonl'):d=json.loads(l);D[d['row']]=d
pair={'00cdf160','00cddb10','004ab170','006e7bd0','006e7b80'}
st=json.load(open(CP+'mech/st.json')) if os.path.exists(CP+'mech/st.json') else {'given':[],'n':0};G=set(st['given'])
L=[r for r in open(CP+'mech/order.txt').read().split() if r in D and r not in G and (D[r]['after']!=0 and (not D[r]['left'] or any(x[0] not in pair for x in D[r]['left'])))]
po=[r for r in D if D[r]['after']!=0 and D[r]['left'] and all(x[0] in pair for x in D[r]['left'])]
out=[];K=44
while len(L)>=K or L and (len(L)>=30 or 'all' in sys.argv):
    k=K if len(L)>K*1.3 or len(L)<=K else (len(L)+1)//2
    b=L[:k];L=L[k:];st['n']+=1;n=os.environ.get('MKB','M')+'%02d'%st['n'];out.append(n);st['given']+=b
    open(CP+'in/%s.tsv'%n,'w').write(''.join(l for r in b for l in R[r]))
json.dump(st,open(CP+'mech/st.json','w'));print('done',len(D),'cured',sum(d['after']==0 for d in D.values()),'pair left',len(po),'waiting',len(L));print(json.dumps(out))
