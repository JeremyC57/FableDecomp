# scan the 541 destructor entries: per using row, where the declaration `virtual ~X();` stands and in which class scope
import re,glob,collections
from common import *
src=src_index();cl=claims();D=inp();B=collections.defaultdict(set)
for f in glob.glob(W+'/rebuild/candidates/manual/naming/link_first/agents/B/plans/lines/*.tsv'):
    for l in open(f,encoding='utf-8',errors='replace'):
        for a in re.findall(r'\b(00[c-f][0-9a-f]{5})\b',l):B[a].add(os.path.basename(f)[:-4])
g=[d for d in D if d['addr']=='00f35b40' and re.match(r'\?\?1[^@]+@[^@]+@NScript@@UAE@XZ$',d['used'])]
print(len(g));st=collections.Counter();rows=set()
for d in g:
    m=re.match(r'\?\?1([^@]+)@([^@]+)@',d['used']);e,s=m.groups()
    for r in d['rows'].split():
        rows.add(r);t=open(src[r],encoding='utf-8',errors='replace').read()
        n=len(re.findall(r'^[ \t]*virtual ~%s\(\);[^\n]*\n'%re.escape(e),t,re.M));n2=len(re.findall(r'~%s\b'%re.escape(e),t))
        st[(n,n2)]+=1
        if (n,n2)!=(1,1):print(r,e,s,n,n2)
print(st,len(rows))
h={r:cl[r] for r in rows if r in cl};print('claimed',collections.Counter(q[1] if len(q)>1 else '?' for q in h.values()),len(h));print(sorted(h)[:40]); 
b=[r for r in rows if r in B];print('B plan',len(b),[(r,B[r]) for r in b][:20])
allr={r for d in D for r in d['rows'].split()}|{d['addr'] for d in D};print('all rows',len(allr),'in B plan',len([r for r in allr if r in B]),'claimed',sorted((r,cl[r][1:4]) for r in allr if r in cl))
