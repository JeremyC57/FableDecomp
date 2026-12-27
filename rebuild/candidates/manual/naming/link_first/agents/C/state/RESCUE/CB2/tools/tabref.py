"""tabref.py KIT [ROW..] : every ??_7 reference in a row's own function against Fable.exe: the dword at the place, its RTTI name, compared with the name in the object (r/KIT/e/ROW.obj)"""
import os,struct,sys,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
secs=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
def f(a):
    a-=0x400000
    for vs,va,rs,rp in secs:
        if va<=a<va+max(vs,rs): return a-va+rp
u=lambda a: struct.unpack_from('<I',x,f(a))[0]
def rt(t):
    try:
        q=f(u(u(t-4)+12))+8; s=x[q:x.index(b'\0',q)].decode(); return s if s.startswith('.?A') else '?'
    except Exception: return '?'
K=sys.argv[1]; R=L+'r/%s/'%K; rows=sys.argv[2:] or open(R+'in.txt').read().split(); bad=ok=0; noown=[]
for a in rows:
    p=R+'e/%s.obj'%a
    if not os.path.exists(p): noown.append(a); continue
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; sp,sn=struct.unpack_from('<II',d,8); st=sp+18*sn; oh=struct.unpack_from('<H',d,16)[0]
    def nm(i):
        r=d[sp+18*i:sp+18*i+8]
        if r[:4]==b'\0\0\0\0': q=st+struct.unpack('<I',r[4:])[0]; return d[q:d.index(b'\0',q)].decode()
        return r.rstrip(b'\0').decode()
    src=open(R+'e/%s.cpp'%a).read(); lf=re.search(r'// Leaf: (\S+)',src); lf=lf.group(1) if lf else ''
    best=None
    for i in range(ns):
        h=20+oh+40*i; sz,rp,rr,_,nr=struct.unpack_from('<IIIIH',d,h+16)
        if d[h:h+5]!=b'.text' or not sz: continue
        rel=[struct.unpack_from('<IIH',d,rr+10*j) for j in range(nr)]; b=bytearray(d[rp:rp+sz]); r=bytearray(x[f(int(a,16)):f(int(a,16))+sz])
        for va,si,ty in rel: b[va:va+4]=r[va:va+4]=b'\0'*4
        if b==r and sz>12: best=rel; break
    if best is None: noown.append(a); continue
    for va,si,ty in best:
        q=nm(si)
        if ty==6 and q.startswith('??_7'):
            t=u(int(a,16)+va); e=rt(t); m=q[4:].split('@@6B')[0]; m=m if m.endswith('@') else m
            w=e[4:].rstrip('@') if e!='?' else '?'
            if m.rstrip('@')==w: ok+=1
            else: bad+=1; print(a,hex(t),'object',m,'| Fable.exe',e)
print(K,'table references right',ok,'other',bad,'rows without own section',len(noown),' '.join(noown))
