# for each self-respell candidate: retail callers not in the user list, with what their source calls the thing (function token grep)
from common import *
I=src_index();D=inp();CL=claims();B=bindings()
c=collections.defaultdict(list)
for l in open(ME+'/tmp/callers.tsv'):
    t,a,k,y=l.rstrip('\n').split('\t')
    if y=='n':c[t].append(a)
idx=[int(x) for x in sys.argv[1:]]
for i in idx:
    d=D[i];a=d['addr'];L=d['landed'];m=re.match(r'\?+(?:\$)?([A-Za-z_]\w+)@',L);tok=m.group(1) if m else L[:20]
    print('#%d %s L=%s  other bound spellings: %s'%(i,a,L[:80],[s[:90] for s,v in B.items() if a in v and s!=d['used']][:4]))
    for r in c[a][:12]:
        t=open(I[r],errors='replace').read();h=[x.strip()[:150] for x in t.splitlines() if a.upper() in x.upper()][:2]
        print('    ',r,CL.get(r,['','-'])[1],'|',' || '.join(h))
    if len(c[a])>12:print('     ... %d'%len(c[a]))
