# objmap.py <head.obj> <new.obj> <old=new>...: HEAD v new object equal once the map renames HEAD's symbols (non-debug sections: name,
# characteristics, bytes, relocation offsets + mapped symbol names; external symbol names). Prints MAP_EQUAL or MAP_DIFF with reasons.
import sys,os
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline')
import reloc_identity as RI
h,n=sys.argv[1:3]; m=dict(x.split('=',1) for x in sys.argv[3:])
def load(p,mp):
    secs,syms=RI.coff_read(p)
    import re
    an=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x########',s)
    nm=lambda i: an(mp.get(syms[i]['name'],syms[i]['name']))
    S=[(s['name'],s['chars'],s['data'],tuple(sorted((o,nm(i)) for o,i in s['relocs'].items()))) for s in secs if 'debug' not in s['name'].lower()]
    E=sorted(mp.get(v['name'],v['name']) for v in syms.values() if v['cls']==2 and not v['name'].startswith('?A0x') and '?A0x' not in v['name'])
    return S,E
hs,he=load(h,m); ns,ne=load(n,{})
why=[]
if len(hs)!=len(ns): why.append(f'section count {len(hs)} v {len(ns)}')
for i,(a,b) in enumerate(zip(hs,ns)):
    for k,lab in enumerate(('name','chars','bytes','relocs')):
        if a[k]!=b[k]: why.append(f'section {i} {a[0]} {lab}'+(f': {sorted(set(a[3])^set(b[3]))[:4]}' if lab=='relocs' else ''))
if he!=ne: why.append('externals: -'+str(sorted(set(he)-set(ne))[:4])+' +'+str(sorted(set(ne)-set(he))[:4]))
print('MAP_EQUAL' if not why else 'MAP_DIFF '+' | '.join(why[:6]))
