"""same.py : every function of the 21 objects, head against kit (bytes, relocations, selection), without the helpers; and the helpers' names -> same.txt"""
import os,sys,re; sys.argv=['x']*3; K=os.environ['K'].rstrip('/')+'/'; sys.path[:0]=[K,os.environ['KEEP']]; import struct; from src import A
def funcs(p):   # every function symbol, static ones too: name -> (selection, bytes with the relocation fields, relocations by name)
    d=open(p,'rb').read(); n,_,sp,ns,oh,_=struct.unpack_from('<HIIIHH',d,2); so=sp+18*ns; S=[]; i=0; names={}
    def nm(b): return d[so+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1') if b[:4]==b'\0'*4 else b.rstrip(b'\0').decode('latin1')
    sel={}
    while i<ns:
        b=d[sp+18*i:sp+18*i+18]; v,s,ty,c,x=struct.unpack_from('<IhHBB',b,8); names[i]=nm(b[:8]); S.append((names[i],v,s,ty,c))
        if c==3 and x and v==0 and ty==0 and s>0: sel[s]=d[sp+18*(i+1)+14]
        i+=1+x
    R={}
    for k,v,s,ty,c in S:
        if ty!=0x20 or s<=0: continue
        h=d[20+oh+40*(s-1):60+oh+40*(s-1)]; z,o,ro=struct.unpack_from('<III',h,16); nr=struct.unpack_from('<H',h,32)[0]; rel=[]
        for j in range(nr): a,y,rt=struct.unpack_from('<IIH',d,ro+10*j); rel.append((a,rt,names[y]))
        assert v==0,(p,k); R[k]=(sel.get(s),d[o:o+z],rel)
    return R
HN=re.compile('EmitIntelligentPointerDeletingDestructor|lzo1x_999_init_match_caller|DefineStatBarDestructor|DefineOwnerDestructor|MixQuadsMMX'); out=[]; N={}; O={}; bad=0
for a in A:
    H=funcs(K+'o/h_%s.obj'%a); B=funcs(K+'o/%s.obj'%a); f=lambda d:{k:(v[0],bytes(v[1]),tuple(map(tuple,v[2]))) for k,v in d.items() if not HN.search(k)}; h,b=f(H),f(B); hb=sorted(bytes(H[k][1]) for k in H if HN.search(k)); bb=sorted(bytes(B[k][1]) for k in B if HN.search(k))
    used=[x for d in (B,) for k in d for _,_,x in d[k][2] if HN.search(x)]; ok=h==b and hb==bb; bad+=not ok; hs=[k for k in B if HN.search(k)]
    for k in hs: N.setdefault(k,[]).append(a)
    for k in H:
        if HN.search(k): O.setdefault(k,[]).append(a)
    assert b
    out.append('%s\t%d functions\t%s\thelpers used %d\t%s'%(a,len(b),'equal' if ok else 'DIFFERENT',len(used),' '.join(hs)))
out+=['rows %d, different %d'%(len(A),bad),'helper names in more than one object: head %d, kit %d'%(sum(len(v)>1 for v in O.values()),sum(len(v)>1 for v in N.values()))]; open(K+'same.txt','w').write('\n'.join(out)+'\n'); print('\n'.join(out))
