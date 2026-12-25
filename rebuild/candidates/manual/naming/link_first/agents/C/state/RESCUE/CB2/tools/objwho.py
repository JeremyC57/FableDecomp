"""objwho.py OBJDIR ROWFILE REGEX : for head and new object of each row the matching symbols, with D (defined, selection) or U (undefined); reads the COFF symbol table directly (fast)"""
import sys,re,struct,os
D,rf,rx=sys.argv[1:4]; rx=re.compile(rx)
def syms(p):
    d=open(p,'rb').read(); ns,=struct.unpack_from('<H',d,2); st,n=struct.unpack_from('<II',d,8); s=st+18*n; o=set(); sel={}; i=0; L=[]
    while i<n:
        q=st+18*i; e=d[q:q+18]; nm=e[:8].rstrip(b'\0').decode('latin1') if e[:4]!=b'\0\0\0\0' else d[s+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0].decode('latin1')
        v,sec,ty,cl,ax=struct.unpack('<IhHBB',e[8:18])
        if cl==3 and ax and v==0 and sec>0: sel[sec]=d[q+18+14]
        L.append((nm,sec,cl)); i+=1+ax
    return {(nm,'U' if sec==0 else 'D%d'%sel.get(sec,0)) for nm,sec,cl in L if rx.search(nm)}
for a in open(rf).read().split():
    for x in('head','new'):
        p='%s/%s.%s.obj'%(D,a,x)
        if os.path.exists(p):
            for nm,k in sorted(syms(p)): print(a,x,k,nm[:120])
