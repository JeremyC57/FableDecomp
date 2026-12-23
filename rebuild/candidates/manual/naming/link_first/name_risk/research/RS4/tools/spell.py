"""spell.py: for copies whose bytes equal the landed row and only a name inside differs: which name is wrong, on which side, and the exact respelling -> work/spell.tsv
The right name of an address: B's settled new name, else the name of the landed row at that address (self.tsv). A name that is no landed row's is looked up in nothing: 'open'."""
import os,pickle,re,collections as C
S=os.environ['S'];H=S+'/research/RS4/'; D,home,_,_=pickle.load(open(H+'work/all.pkl','rb')); L=pickle.load(open(H+'work/final.pkl','rb'))
addr=C.defaultdict(set); name=C.defaultdict(set)
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    a,n=l.rstrip('\n').split('\t')[:2]; addr[n].add(a); name[a].add(n)
new={}
for l in open(S+'/research/B_plans/FINISHED.tsv',errors='replace'):
    w=l.rstrip('\n').split('\t')
    if len(w)>5 and w[5][:1]=='?': new[w[0]]=w[5]
if __name__=='__main__':
    P=C.defaultdict(list)
    for d in L:
        if d['v']!='other spelling': continue
        a,b=D[d['n']][home[d['n']]][1],D[d['n']][d['ob']][1]
        for x,y in zip(a,b):
            if x!=y: P[(x[2],y[2])].append(d)
    with open(H+'work/spell.tsv','w') as f:
        for (x,y),v in sorted(P.items(),key=lambda t:-len(t[1])):
            f.write('\t'.join((str(len(v)),x[:110],','.join(sorted(addr[x])),y[:110],','.join(sorted(addr[y])),','.join(sorted({d['home'] for d in v}))[:60],','.join(sorted({d['method'] for d in v}))))+'\n')
