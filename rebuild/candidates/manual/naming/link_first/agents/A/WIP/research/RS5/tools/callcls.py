from db import *
F=[l.split('\t') for l in open(ME+'/work/FACTS.tsv').read().split('\n')[1:-1]]
CA=tsv(ME+'/CALLS.tsv')
SI=collections.defaultdict(list)
for q in tsv(ME+'/work/SITES.tsv'):
    if len(q)>8: SI[int(q[0])].append(q)
def cat(q):
    i,k,w,a,x,p=int(q[0]),*q[1:6]
    if not a: return 'unread'
    if a in HOT: return 'HOT'
    if w=='tab': return 'table'
    cp=[s[8] for s in SI[i]]
    if re.match(r'__alloca_probe|__chkstk',x): return 'alloca'
    if x.startswith('_$E'): return 'E2'
    if '?A0x' in x and bl(x)==bl(p): return 'A0'
    if any(c.startswith('static') for c in cp) or bl(x)==bl(p): return 'static'
    if x.startswith('??1') and k=='H': return 'helperdtor'
    if k=='H': return 'helper'
    return 'use'
if __name__=='__main__':
    c=collections.Counter(cat(q) for q in F); print(c,sum(c.values()))
    for t in sys.argv[1:]:
        print('#####',t)
        sel=[q for q in F if cat(q)==t]; D=dem([q[4] for q in sel]+[q[5] for q in sel])
        sh=lambda s:re.sub(r'\b(class|struct|enum|__thiscall|__cdecl|public:|union|private:|protected:) ','',s)
        for q in sel:
            i=int(q[0]); rw=CA[i][5].split()
            print(q[0],q[1],q[3],who(q[3])[:8],'| X',q[6][:12],sh(D[q[4]])[:110],'| P',q[7][:12],q[9][:14],sh(D[q[5]])[:110],'n'+q[11],'| rows',' '.join(r+('*'if who(r)!='free' else '') for r in rw[:4]),len(rw),'|',SI[i][0][8][:26] if SI[i] else '')
