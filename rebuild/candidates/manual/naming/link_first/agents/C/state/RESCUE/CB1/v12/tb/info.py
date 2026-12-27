"""info.py: for every open row (rows.lst): own name, the class tables its HEAD object holds (symbol, slots), the table address in Fable.exe with the class of its type descriptor and its slot count, header, claims"""
import os,sys,re,struct,collections,glob
sys.path.insert(0,os.environ['L']+'/t'); import lib
D=os.environ['L']+'/v12/tb/'; H=glob.glob(os.environ['L']+'/v12/kt/head_*')[0]; O=os.environ['L']+'/v12/kt/obj/T_TABLES/'; S=os.environ['S']
exe=lib.exe(); 
def dw(v):
    try: return lib.dw(v)
    except Exception: return 0
def istext(v): 
    s=exe['s'][0]; return 0x400000+s[1]<=v<0x400000+s[1]+s[0]
def rtti(t):
    loc=dw(t-4)
    if not loc or istext(loc): return ('?',0)
    td=dw(loc+12); off=dw(loc+4)
    try: b=lib.rd(td+8,200).split(b'\0')[0].decode('latin1')
    except Exception: return ('?',0)
    return (b if b.startswith('.?A') else '?',off)
OT=set()
for l in open(S+'/tmp1/OPEN_TABLES.tsv').read().splitlines()[1:]:
    OT.add(l.split('\t')[2])
def nslots(t):
    n=0
    while istext(dw(t+4*n)):
        n+=1
        v=t+4*n
        # next table starts after a locator
        if dw(v) and not istext(dw(v)): break
    return n
SS=lib.selfs() if hasattr(lib,'selfs') else {}
def tabs(p):
    d=open(p,'rb').read(); _,ns,_,sp,n,opt,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+n*18; r=[]; i=0; sec=[]
    for s in range(ns):
        q=struct.unpack_from('<8sIIIIIIHHI',d,20+opt+40*s); sec.append((q[3],q[5],q[7]))
    while i<n:
        o=sp+i*18; nm=(d[st+struct.unpack_from('<I',d,o+4)[0]:].split(b'\0',1)[0] if d[o:o+4]==b'\0\0\0\0' else d[o:o+8].rstrip(b'\0')).decode('latin1'); v,se,ty,cl,ax=struct.unpack_from('<IhHBB',d,o+8)
        if nm.startswith('??_7'): r.append((nm,(sec[se-1][0]-v)//4 if se>0 else 'ext'))
        i+=1+ax
    return r
INC=H+'/rebuild/include/'; hd=set(os.listdir(INC+'engine'))
cl=open(H+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv').read() if os.path.exists(H+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv') else lib.sh('') if hasattr(lib,'sh') else ''
R=collections.defaultdict(list)
for l in open(S+'/tmp1/OPEN_TABLES.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    for a in re.findall(r'\b00[0-9a-f]{6}\b',q[4]): R[a].append((q[2],q[1],q[3]))
C=lib.cat()
for a in open(D+'rows.lst').read().split():
    f=C[a]['Source']; print('%s %s'%(a,f.split('/')[-1][:-4]))
    ob=dict(tabs(O+a+'.h.obj'))
    for t,fa,nm in R[a]:
        c,off=rtti(int(t,16)); k=re.sub(r'^\.\?A[VU]|@@$','',c); parts=[x for x in k.split('@') if x]; h='_'.join(reversed(parts))+'.h'
        print('    %s %-14s %-60s obj %s exe %s  rtti %s off %d  hdr %s'%(t,fa,nm[:60],[v for n,v in ob.items() if n==nm or nm.startswith(n[:len(nm)])][:3],nslots(int(t,16)),k[:70],off,h if h in hd else ('-- '+h)))
    oth=[(n,v) for n,v in ob.items() if n not in [x[2] for x in R[a]]]
    if oth: print('    other tables in the object:',' '.join('%s:%s'%(n[4:60],v) for n,v in oth)[:300])
