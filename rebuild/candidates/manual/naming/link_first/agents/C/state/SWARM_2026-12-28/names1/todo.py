"""todo.py: every (address, row, name now, name wanted) of all rows to change -> todo.pkl"""
from grade import *
perA,_=pickle.load(open(HERE+'an3.pkl','rb')); T=set()
for x,(own,extra) in perA.items():
    w=D[x]['right']
    for a in own:
        olds={s for s,v in BYT[x].items() if a in v and nn(s)!=nn(w)}
        if a==x and nn(P.get(x+'#self',''))!=nn(w): olds.add(P[x+'#self'])
        T|={(x,a,o,w) for o in olds}
R=pickle.load(open(HERE+'addr.pkl','rb'))[0]
for r in R:                                              # double names, joined and late addresses
    if r['x'] in perA or r['k'] in 'T' or not re.match(r'[?_@]',r['w']) and r['k']!='N': continue
    for a in r['rows']:
        for s in {s for s,v in BYT.get(r['x'],{}).items() if a in v}|({P.get(a+'#self','')} if a==r['x'] else set()):
            if s and nn(s)!=nn(r['w']): T.add((r['x'],a,s,r['w']))
pickle.dump(sorted(T),open(HERE+'todo.pkl','wb')); w=set(open('/dev/stdin').read().split()); h={q[1] for q in T}; print(len(T),'rows',len(h),'write rows without an entry',len(w-h),sorted(w-h)[:12])
