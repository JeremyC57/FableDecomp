"""cls.py [-f] CLASS...: members of a class in Ego_r.pdb (all functions with access and virtual flag, -f also fields and bases); FableWin.pdb only where its function list differs"""
import os,sys
S=os.environ['S']; os.environ.setdefault('LT',S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools'); sys.path.insert(0,S+'/lanes/CB3/nv/pt'); import pdbtypes
a=sys.argv[1:]; F='-f' in a; a=[x for x in a if x!='-f']; P=[pdbtypes.T(S+'/pdb/debug tlc/%s.pdb'%p) for p in ('Ego_r','FableWin')]
def lines(p,c):
    r=p.cls(c)
    if not r: return None
    if os.environ.get('RAW'): print(r[0] if not isinstance(r[0],(list,dict)) else str(r[0])[:600]); print(r[1][:2]); print([str(x)[:300] for x in r[2:]])
    return ['%-9s %-10s %s%s'%(m.get('access','?'),m['prop']+('' if m['slot'] is None else ' %d'%(m['slot']//4)),m['text'],' [made]' if m['artificial'] else '') for m in r[1]],r
for c in a:
    e=lines(P[0],c); f=lines(P[1],c); print('=====',c,'' if e else 'NO Ego_r record','' if f else 'NO FableWin record')
    for l in (e or f or [[]])[0]: print('  ',l)
    if e and f: [print('   FableWin only:',l) for l in f[0] if l not in e[0]]; [print('   Ego_r only:',l) for l in e[0] if l not in f[0]]
if F:
    from pdbtypes import u4,ACC
    for c in a:
        for n,p in zip(('Ego_r','FableWin'),P):
            if c not in p.full: continue
            k,b=p.t[p.full[c]]
            print('--',c,n,'data',' | '.join('%s %s +%x %s'%(ACC[x[4]],p.ty(x[3]),x[2],x[1]) for x in p.fields(u4(b,4)) if x[0]=='member'))
