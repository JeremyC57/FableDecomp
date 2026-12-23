from db import *
import pickle
C=tsv(ME+'/CALLS.tsv'); SH={r[0]:r for r in tsv(ME+'/SHARED.tsv')}
want=set()
for r in C: want.add(bl(r[1])); want.add(bl(selfn.get(r[3],r[2])))
for r in SH: want.add(bl(r))
ref=collections.defaultdict(set);df=collections.defaultdict(set)
for l in open(LP+'/coff.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    n=bl(q[2])
    if n in want: (ref if q[1]=='U' else df)[n].add(q[0])
tg=collections.defaultdict(lambda:collections.defaultdict(set))
for l in open(OUT+'/uses_all.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); n=bl(q[0])
    if n in want: tg[n][q[6]].add(q[1])
mv=collections.defaultdict(set)
for r in tsv(OUT+'/cut/moved.tsv'): mv[(bl(r[4]),r[5])].add(r[0])
pickle.dump((dict(ref),dict(df),{k:dict(v) for k,v in tg.items()},dict(mv)),open(ME+'/work/uses.pkl','wb'))
st=lambda n:'/'.join(sorted(pdb.get(bl(n),())))
out=open(ME+'/work/FACTS.tsv','w')
print('i','where','why','addr','x','p','x_pdb','p_pdb','x_self_rows','p_status','p_desc','p_rows','own','nrows','x_targets',sep='\t',file=out)
WY={"row at the use's own address":'row','table of several addresses':'tab','shared':'shared','address not readable':'unread'}
for i,r in enumerate(C):
    a=r[3];x=r[1];p=selfn.get(a,r[2]); t=tg[bl(x)]
    print(i,'H' if 'helper' in r[0] else 'R',WY[r[4]],a,x,p,st(x),st(p),' '.join(rowsof.get(bl(x),[])[:5]),names.get(a,['','','?'])[2],desc.get((a,bl(p)),''),len(rowsof.get(bl(p),[])),owner(a),len(r[5].split()),' '.join('%s:%d'%(k,len(v)) for k,v in sorted(t.items(),key=lambda z:-len(z[1]))[:6]),sep='\t',file=out)
