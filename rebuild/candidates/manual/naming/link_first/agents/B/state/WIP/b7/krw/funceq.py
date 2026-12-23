"""funceq.py HEAD.obj NEW.obj HEAD_LEAF NEW_LEAF MAP : the parent's .text and its associative .text$x / .xdata$x sections, equal bytes and equal relocations under the map ($L / $T labels by place)"""
import sys,os,struct
sys.path.insert(0,os.environ['W']+'/'+os.environ['LT']+'/coordinator'); sys.path.insert(0,os.environ['W']+'/'+os.environ['LT']+'/coordinator/kit')
from objeq_rename import coff,N
from lmap import assoc
h,n,hl,nl,mf=sys.argv[1:6]; M={hl:nl,'__ehhandler$'+hl:'__ehhandler$'+nl}
for l in open(mf): q=l.rstrip('\n').split('\t'); M[q[0]]=q[1]
def rd(p,leaf):
    secs,syms=coff(p); a=assoc(p); d=[s for s in syms.values() if s['name']==leaf and s['sec']>0]; assert len(d)==1,(p,leaf,len(d)); s0=d[0]['sec']
    raw=open(p,'rb').read(); L=[s0]+[k for k in sorted(a) if a[k]==s0]; pos={}
    for s in syms.values():
        if s['sec'] in L and s['name'][:2] in ('$L','$T'): pos[s['name']]=(L.index(s['sec']),s['val'] if 'val' in s else s.get('value'))
    out=[]
    for k in L:
        s=secs[k-1]; rel=[]
        for o,i,t in s['rel']: x=syms[i]['name']; rel.append((o,t,pos.get(x,N(x))))
        out.append((s.get('name'),s['size'],s.get('raw') or s.get('data') or s.get('bytes'),rel))
    return out
a,b=rd(h,hl),rd(n,nl); ok=len(a)==len(b); K0=list(coff(h)[0][0].keys())
for x,y in zip(a,b):
    if x[:3]!=y[:3]: ok=False; print('  bytes differ',x[0],x[1],y[1])
    rx=[(o,t,M.get(z,z) if isinstance(z,str) else z) for o,t,z in x[3]]
    if rx!=y[3]: ok=False; print('  relocs',x[0],[(p,q) for p,q in zip(rx,y[3]) if p!=q][:4])
print('FUNCEQ','PASS' if ok else 'FAIL',len(a),'sections',[x[0] for x in a],'' if ok else K0)
