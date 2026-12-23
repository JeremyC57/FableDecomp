from copies import *
F=[l.split('\t') for l in open(ME+'/work/FACTS.tsv').read().split('\n')[1:-1]]
C=tsv(ME+'/CALLS.tsv')
import tabs
c=collections.Counter(); ex={}
perrow=collections.defaultdict(lambda:collections.defaultdict(set))
for q in F:
    if q[2]!='tab': continue
    k=tabs.cls(int(q[3],16))
    if not k: continue
    for a in C[int(q[0])][5].split(): perrow[a][q[4]].add(q[3])
multi=[a for a,d in perrow.items() if any(len(v)>1 for v in d.values())]
print(len(perrow),'rows; one local name for several tables:',len(multi),multi)
for a,d in perrow.items():
    for x in d:
        nm=x[4:].split('@')[0]
        t=open(src[a],errors='replace').read() if a in src else ''
        m=re.search(r'\b(struct|class)\s+%s\b\s*(?::\s*(?:public\s+|private\s+)?([\w:<>]+))?\s*\{'%re.escape(nm),t)
        inc='hdr' if 'engine/CIntelligentPointer.h' in t else ''
        k=(nm,('local:'+m.group(1)+':'+str(m.group(2))) if m else 'elsewhere',inc,who(a).split(':')[0]); c[k]+=1; ex.setdefault(k,a)
for k,v in c.most_common(): print(v,k,ex[k])
