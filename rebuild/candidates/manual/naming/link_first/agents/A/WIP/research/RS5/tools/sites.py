"""every use behind CALLS.tsv: object, the function the use sits in, that function's rows, who defines the used name there"""
from copies import *
C=tsv(ME+'/CALLS.tsv')
mv=collections.defaultdict(list)
for r in tsv(OUT+'/cut/moved.tsv'): mv[(bl(r[4]),r[5])].append((r[0],int(r[1]),int(r[2],16)))
def inside(o,sec,off):
    best=None
    code=o.secs[sec-1][9]&0x20
    for i,(n,s,v,c,f) in o.syms.items():
        if s==sec and c in(2,3) and v<=off and (f or not code) and not n.startswith('.'):
            if best is None or v>=best[0]: best=(v,n)
    if best is None:
        for i,(n,s,v,c,f) in o.syms.items():
            if s==sec and c==2 and v<=off and (best is None or v>=best[0]): best=(v,n)
    return best[1] if best else o.secs[sec-1][0].rstrip(b'\0').decode()
if __name__=='__main__':
    out=open(ME+'/work/SITES.tsv','w'); n=0
    print('i','retail','x','obj','sec','off','inside','inside_rows','copy',sep='\t',file=out)
    for i,r in enumerate(C):
        want=set(r[5].split())
        for a,s,f in sorted(set(mv.get((bl(r[1]),r[3]),()))):
            o=obj(a); w=inside(o,s,f)
            k=cmp(a,r[1],int(r[3],16)) if r[3] else ('?','')
            print(i,r[3],r[1],a,s,'%x'%f,w,' '.join(rowsof.get(bl(w),[])[:4]),k[1]+' '+k[0],sep='\t',file=out); n+=1
    print(n)
