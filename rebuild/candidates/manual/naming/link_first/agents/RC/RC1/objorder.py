"""order in which the retail compiler's existing objects hold the twin COMDATs (reads objects only, compiles nothing)"""
import struct,os,sys,collections,re,pickle,time
def syms(p):
    d=open(p,'rb').read()
    if len(d)<20: return
    m,ns,ts,ps,n,oh,ch=struct.unpack_from('<HHIIIHH',d,0)
    if m!=0x14c or not ps or ps+n*18>len(d): return
    st=ps+n*18; r=[]; i=0; sec=[struct.unpack_from('<I',d,20+oh+40*k+16)[0] for k in range(ns)]
    while i<n:
        e=d[ps+i*18:ps+i*18+18]
        v,s,t,c,a=struct.unpack_from('<IhHBB',e,8)
        if s>0 and c in(2,3) and t==0x20:
            if e[:4]==b'\0\0\0\0':
                o=st+struct.unpack_from('<I',e,4)[0]; nm=d[o:d.index(b'\0',o)]
            else: nm=e[:8].rstrip(b'\0')
            r.append((s,v,nm.decode('latin1'),sec[s-1] if s<=ns else 0))
        i+=1+a
    return r
root='../..'; out=collections.defaultdict(dict); N=0; t0=time.time()
for dp,dn,fn in os.walk(root):
    if dp.startswith('../../pdb'): dn[:]=[]; continue
    dn[:]=[x for x in dn if x!='.git']
    for f in fn:
        if not f.endswith('.obj'): continue
        p=os.path.join(dp,f)
        if os.path.islink(p): continue
        try: r=syms(p)
        except Exception: continue
        N+=1
        if not r: continue
        k=[x for x in r if re.match(r'^\?(\?[01]|clear@)\?\$(_Rb_tree|map|set|multimap|_List_base|list)@',x[2])]
        if len(k)>1: out[tuple(k)].setdefault('p',[]).append(p); out[tuple(k)]['n']=len(r)
pickle.dump(dict(out),open('objorder.pkl','wb')); print(N,'objects',len(out),'distinct sets',round(time.time()-t0))
