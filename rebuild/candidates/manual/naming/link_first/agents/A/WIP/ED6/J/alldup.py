# strong (external, no pick-any) functions of every landed object (29 Dec), thin rows left out; those defined in two objects
import os,re,struct,collections,sys
W=os.environ['W']+'/'; S=os.environ['S']; D=collections.defaultdict(set); n=thin=miss=0
for p in open('w/J/cpps.txt').read().split():
    a=p[-12:-4]; s=open(W+p,encoding='latin1').read()
    if re.search(r'#include "[^"]*src/compiled/',s): thin+=1; continue
    o=S+'/lanes/LK2/lp5/obj/%s.obj'%a
    if not os.path.exists(o): miss+=1; continue
    b=open(o,'rb').read(); n+=1; _,ns,_,ps,nn,_,_=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; sel={}; F=[]; i=0
    while i<nn:
        q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
        if c==3 and ax and v==0 and sc>0 and sc not in sel: sel[sc]=b[q+32]
        if c==2 and sc>0: F.append((q,sc))
        i+=1+ax
    for q,sc in F:
        if sel.get(sc,0) in(0,1):
            h=20+40*(sc-1); nm=b[h:h+8].rstrip(b'\0')
            x=b[q:q+8]; g=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); D[g,nm.decode('latin1')[:5]].add(a)
open('w/J/ALLDUP.tsv','w').write(''.join('%s\t%s\t%d\t%s\n'%(g,k,len(A),' '.join(sorted(A))) for (g,k),A in sorted(D.items()) if len(A)>1))
print(n,'objects',thin,'thin',miss,'without an object'); print('END')
