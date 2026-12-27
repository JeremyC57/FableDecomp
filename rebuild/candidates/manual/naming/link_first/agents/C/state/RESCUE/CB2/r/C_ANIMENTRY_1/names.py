import os,sys,re,struct,subprocess
sys.argv=['x','']; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
A=tri.A; M=A+'v/hm/'
def syms(o):
    d=open(o,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; st,n=struct.unpack_from('<II',d,8); strt=st+18*n; sel={}; out={}; i=0
    while i<n:
        e=d[st+18*i:st+18*i+18]; nm=e[:8]; nm=d[strt+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0'); v,sec,ty,cl,ax=struct.unpack_from('<IhHBB',e,8)
        if cl==3 and ax and sec>0 and v==0 and nm.startswith(b'.'): sel[sec]=d[st+18*(i+1)+14]
        if cl==2 and sec>0 and (ty&0x20): out[nm.decode()]=(sec,)
        i+=1+ax
    return {k:sel.get(v[0],0) for k,v in out.items()}
for a in open(A+'in_all.txt').read().split():
    k=M+a+'.obj'
    if not os.path.exists(k): open(M+a+'.cpp','w',encoding='latin-1').write(tri.src(a)); tri.cc(M+a+'.cpp',k,a)
    h=syms(k); e=syms(A+'e/%s.obj'%a); s=tri.SELF.get(a,'-')
    own=[x for x in h if x==s] or ['NOT SELF: '+' '.join(x for x in h if x not in e)[:200]]
    print(a,'| HEAD',own[0][:110],h.get(s),'| KIT',e.get(s),'' if s in e else 'NEW NAMES '+' ; '.join('%s %d'%(x[:150],e[x]) for x in e if x not in h)[:500])
