# functions that are strong (external, no COMDAT) in more than one object of a vendor row, thin rows left out
import sys,os,glob,re; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
D=collections.defaultdict(list); n=thin=0
for p in open('w/J/cpps.txt').read().split():
    if not re.search(r'/(libvorbis|libogg|ogg|zlib|lzo|LZO|vorbis)[^/]*$' if not os.environ.get('ALL') else r'(C[A-Z]|libvorbis|libogg|ogg|zlib|lzo|LZO|vorbis)[^/]*$',p): continue
    s=open(W+p,encoding='latin1').read(); a=p[-12:-4]
    if re.search(r'#include "[^"]*src/compiled/',s): thin+=1; continue
    o=S+'/lanes/LK2/lp5/obj/%s.obj'%a
    if not os.path.exists(o): continue
    n+=1; b=open(o,'rb').read(); ob=Ob(o); hd=struct.unpack_from('<HH',b,0)[1]
    ps,nn=struct.unpack_from('<II',b,8); sel={}; i=0
    while i<nn:
        o2=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,o2+8)
        if c==3 and ax and v==0 and sc>0 and sc not in sel: sel[sc]=b[o2+18+14]
        i+=1+ax
    for f,(sc,v,c) in ob.fn.items():
        if c==2 and sel.get(sc,0) in(0,1): D[f].append(a)
print(n,'objects',thin,'thin')
for f,A in sorted(D.items()):
    if len(A)>1: print(f,A,'home',sorted(T.get(f,())),[compare(Ob(S+'/lanes/LK2/lp5/obj/%s.obj'%a),f,h)[0] for a in A for h in sorted(T.get(f,()))[:1]])
