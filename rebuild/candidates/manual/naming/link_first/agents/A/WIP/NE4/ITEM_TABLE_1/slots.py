"""slots.py DIR : every class table in the row objects against the table in Fable.exe, slot by slot; names resolved through the Leaf lines of the landed rows"""
import os,re,struct,sys,glob
sys.argv,D=['x','none'],sys.argv[1]; W=os.environ['W']
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rd(a,k):
    for _,vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
A={}
for f in glob.glob(W+'/rebuild/src/compiled/00/c[13]/*.cpp'):
    m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); A.setdefault(m[1],f[-12:-4]) if m else 0
A.update({'__purecall':'00bfea08','?Validate@CItemTable@@UAEXXZ':'00c348f0','?Find@CItemTable@@UAEJJPAK0@Z':'00c34930'})
T={'CItem':0x12b3420,'CItemTable':0x12b3444,'CHashedItem':0x12b3474,'CKeyedItem':0x12b3498,'CSingleItemTable':0x12b504c}; seen={}
for p in sorted(glob.glob(D+'/*.n.obj')):
    b=open(p,'rb').read(); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; ho=20+struct.unpack_from('<H',b,16)[0]
    nm=lambda x: b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0].decode() if x[:4]==b'\0'*4 else x.rstrip(b'\0').decode()
    sy=[];i=0
    while i<ns: q=so+18*i; x=(nm(b[q:q+8]),)+struct.unpack_from('<IhHBB',b,q+8); sy+=[x]+[None]*x[5]; i+=1+x[5]
    for x in sy:
        if x and x[0].startswith('??_7') and x[2]>0:
            c=x[0][4:-6].rstrip('@'); c=x[0][4:x[0].index('@@')]; vs,va,rs,rp,rl,_,nr=struct.unpack_from('<IIIIIIH',b,ho+40*(x[2]-1)+8); r=sorted(struct.unpack_from('<IIH',b,rl+10*k) for k in range(nr)); out=[]
            for ra,si,ty in r:
                y=sy[si][0].replace('??_E','??_G'); w='%08x'%struct.unpack('<I',rd(T[c]+ra,4))[0]; out.append('ok' if A.get(y)==w else 'BAD %s want %s have %s'%(y,w,A.get(y)))
            seen.setdefault((c,len(r),tuple(out)),[]).append(os.path.basename(p)[:8])
for (c,k,out),w in seen.items(): print(c,'%08x'%T[c],k,'slots','ALL OK' if set(out)=={'ok'} else [x for x in out if x!='ok'],'in',len(w),'objects')
