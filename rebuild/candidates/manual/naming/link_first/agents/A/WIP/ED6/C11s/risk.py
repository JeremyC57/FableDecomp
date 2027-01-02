import csv,os,collections
W=os.environ['W']+'/'; O=W+'rebuild/oracles/link_order'
first={tuple(l.split('\t')[:2]) for l in open(O+'_first.tsv',encoding='latin1')}
L=[l.rstrip('\n').split('\t') for l in open('w/J/PAIRS2.tsv',encoding='latin1')]
c=collections.Counter(); bad=collections.defaultdict(list)
for src,h,a,g,u,rs,pl,p,v,fn in L:
    if p=='9': continue
    c[v or 'not run',pl,'guarded' if (h,a) in first else 'not guarded']+=1
    if v=='differs' and (pl!='behind' or (h,a) not in first): bad[h,g,pl,(h,a) in first,fn].append(a)
import pickle; pickle.dump(dict(bad),open('w/J/bad.pkl','wb'))
for k,n in sorted(c.items()): print(n,*k)
print('kinds to look at',len(bad),'pairs',sum(map(len,bad.values())))
for (h,g,pl,gu,fn),A in sorted(bad.items(),key=lambda x:(x[0][2]=='behind',x[0])): print(h,A[0],len(A),pl,'guarded' if gu else 'NOT guarded',fn[:100],sep='\t')
