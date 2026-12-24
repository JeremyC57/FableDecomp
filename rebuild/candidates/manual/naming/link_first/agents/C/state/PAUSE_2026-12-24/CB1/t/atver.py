# atver.py: compile each changed row of W, compare its Leaf function with Fable.exe: bytes masked, and every reloc target address
import sys,os,re,struct; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
from concurrent.futures import ThreadPoolExecutor
exec(open(os.environ['L']+'/t/varuse.py').read().split("d=open(")[1].join(['d=open(','']).split("C=sorted")[0]) if 0 else None
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S_=[struct.unpack_from('<8sIIII',d,so+40*i) for i in range(n)]
def off(va):
    for s in S_:
        if s[2]<=va-0x400000<s[2]+s[3]: return va-0x400000-s[2]+s[4]
def cstr(va): o=off(va); return d[o:d.index(b'\0',o)].decode('latin1')
rows=sorted({re.search(r'_([0-9a-f]{8})\.cpp',l)[1] for l in subprocess.run(['git','-C',W,'status','--porcelain','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if l})
def go(a):
    o=L+'/obj/av_%s.obj'%a; r=cc(src(a),o,flags(a)); 
    if r[0]: return a,'CC '+r[1][-200:]
    leaf=re.search(r'^// Leaf: *(\S+)',open(W+'/'+src(a)).read(),re.M)[1]
    b=open(o,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,k=struct.unpack_from('<II',b,8); st=sp+18*k; i=0; S={}
    while i<k:
        q=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0] if q[:4]==b'\0'*4 else q[:8].rstrip(b'\0')).decode('latin1'); v,sec,t,c,x=struct.unpack_from('<IhHBB',q,8); S[i]=(nm,v,sec,c); i+=1+x
    f=[x for x in S.values() if x[0]==leaf and x[2]>0]
    if len(f)!=1: return a,'NO LEAF '+leaf
    q=struct.unpack_from('<8sIIIIIIHHI',b,20+40*(f[0][2]-1)); by=bytearray(b[q[4]:q[4]+q[3]]); va=int(a,16); g=bytearray(d[off(va):off(va)+len(by)]); T=[]
    for j in range(q[7]):
        p,si,t=struct.unpack_from('<IIH',b,q[5]+10*j); w=struct.unpack_from('<I',g,p)[0]; tgt=w if t==6 else (w+va+p+4)&0xffffffff; nm=S[si][0]
        if nm.startswith('??_C'):
            y=S[si]; z=struct.unpack_from('<8sIIIIIIHHI',b,20+40*(y[2]-1)); lit=b[z[4]:z[4]+z[3]].split(b'\0')[0].decode('latin1'); T.append(('LIT',lit==cstr(tgt)))
        else: T.append((nm.split('@@')[0][:40],'%08x'%tgt))
        by[p:p+4]=b'\0'*4; g[p:p+4]=b'\0'*4
    return a,('EQUAL' if by==g else 'DIFF'),leaf,len(by),T
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(go,rows): print(*r)
