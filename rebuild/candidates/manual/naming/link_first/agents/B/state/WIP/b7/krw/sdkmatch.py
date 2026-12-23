import sys,struct,glob,re,os,subprocess
W=os.environ['W']; sys.path.insert(0,W+'/'+os.environ['LT']+'/coordinator')
from objeq_rename import coff
e=open('/opt/fable_retail/Fable.exe','rb').read(); pe=struct.unpack_from('<I',e,60)[0]; n=struct.unpack_from('<H',e,pe+6)[0]; so=pe+24+struct.unpack_from('<H',e,pe+20)[0]
for i in range(n):
    s=e[so+40*i:so+40*i+40]
    if s[:5]==b'.text': va,rs,ro=struct.unpack_from('<III',s,12); T=e[ro:ro+rs]; TV=0x400000+va
LO=0xC69000-TV; HI=0xC8B000-TV
def rd(p):
    d=open(p,'rb').read(); _,ns,_,ps,nsy,oh,_=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*nsy; sy={}; i=0
    while i<nsy:
        o=ps+18*i; nm=d[o:o+8]; nm=nm.rstrip(b'\0').decode() if nm[:4]!=b'\0'*4 else d[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0')[0].decode()
        v,sec=struct.unpack_from('<Ih',d,o+8); sy[i]=(nm,v,sec,d[o+16]); i+=1+d[o+17]
    for k in range(ns):
        o=20+oh+40*k; sz,rp,rr,_,nr=struct.unpack_from('<IIIIH',d,o+16); 
        fn=[q[0] for q in sy.values() if q[2]==k+1 and q[1]==0 and q[3]==2]
        if d[o:o+5]!=b'.text' or not fn: continue
        R=[struct.unpack_from('<IIH',d,rr+10*j) for j in range(nr)]; b=bytearray(d[rp:rp+sz]); m={x for r in R for x in range(r[0],r[0]+4)}
        yield fn[0],bytes(b),m,[(r[0],sy[r[1]][0],r[2]) for r in R]
land={}
for a in glob.glob(W+'/rebuild/src/compiled/00/c[678]/*.cpp'):
    q=re.search(r'_([0-9a-f]{8})\.cpp$',a)
    if q: t=open(a,errors='replace').read(); l=re.search(r'^// Leaf: (\S+)',t,re.M); land[int(q[1],16)]=l[1] if l else os.path.basename(a)
for o in sys.argv[1:]:
    print('==',os.path.basename(o))
    for f,b,m,R in rd(o):
        if len(b)<12 and not m or len(b)<8: print('  short',f,len(b)); continue
        x=re.compile(b''.join(b'.' if i in m else re.escape(b[i:i+1]) for i in range(len(b))),re.S); H=[y.start()+TV for y in x.finditer(T,max(0,LO),HI)]
        print('  %-60s %4d '%(f[:60],len(b)),' '.join('%08x[%s]'%(h,land.get(h,'-')[:60]) for h in H[:4]),'...' if len(H)>4 else '')
