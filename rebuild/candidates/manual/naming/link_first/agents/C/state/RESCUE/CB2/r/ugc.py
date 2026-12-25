# ugc.py KIT.. : ahead of gate step 5 on the trial objects: named copies in r/KIT/e/ROW.obj that differ from their home in Fable.exe and are not word for word HEAD's copy (r/KIT/cmp/ROW.head.obj)
import sys,struct,os,re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
def rd(v,c):
    r=v-0x400000
    for vs,va,rs,rp in SS:
        if va<=r<va+max(vs,rs): return x[rp+r-va:rp+r-va+c]
def obj(p):
    d=open(p,'rb').read(); n,=struct.unpack_from('<H',d,2); st,ns=struct.unpack_from('<II',d,8); stb=st+18*ns; D={}
    def nm(o):
        if d[o:o+4]==b'\0\0\0\0':
            q=stb+struct.unpack_from('<I',d,o+4)[0]; return d[q:d.index(b'\0',q)].decode('latin1')
        return d[o:o+8].rstrip(b'\0').decode('latin1')
    N=[None]*ns; i=0; S=[]
    while i<ns:
        N[i]=nm(st+18*i); v,sec,ty,cl,aux=struct.unpack_from('<IhHBB',d,st+18*i+8)
        if cl==2 and sec>0 and v==0: S.append((N[i],sec))
        i+=1+aux
    for s,sec in S:
        h=20+40*(sec-1); sz,rp,rr=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32); fl,=struct.unpack_from('<I',d,h+36)
        if not fl&0x20: continue
        b=bytearray(d[rp:rp+sz]); R=[]
        for j in range(nr):
            off,sy,t=struct.unpack_from('<IIH',d,rr+10*j); R.append((off,t,N[sy])); b[off:off+4]=b'\0'*4
        D[s]=(bytes(b),tuple(R))
    return D
land={}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: land[q[1]]=q[0]
for K in sys.argv[1:]:
    R=L+'r/'+K+'/'; H=dict(land)
    for l in open(R+'HAND0.tsv') if os.path.exists(R+'HAND0.tsv') else []:
        q=l.rstrip('\n').split('\t')
        if len(q)<3: continue
        H.pop(q[1],None); H[q[2]]=q[0]
    n=0
    for a in open(R+'in.txt').read().split():
        f=R+'e/%s.obj'%a; g=R+'cmp/%s.head.obj'%a
        if not os.path.exists(f): print(K,a,'no object'); continue
        E=obj(f); G=obj(g) if os.path.exists(g) else {}
        for s,(b,r) in E.items():
            h=H.get(s)
            if not h or h==a: continue
            t=rd(int(h,16),len(b)); t=bytearray(t or b'')
            for off,_,_ in r: t[off:off+4]=b'\0'*4
            if bytes(t)==b: continue
            if s in G and G[s]==(b,r): continue
            n+=1; print(K,a,'CHANGED' if s in G else 'NEW',h,len(b),s[:130])
    print(K,'copies that differ and are not as at HEAD:',n)
