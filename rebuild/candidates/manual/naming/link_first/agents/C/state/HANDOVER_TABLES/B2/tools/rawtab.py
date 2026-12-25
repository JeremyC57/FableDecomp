"""rawtab.py OBJ TABLESYM VA: every slot of a class table in an object against the dwords in Fable.exe, own reader (no gate code)"""
import sys,struct,os,re
o,sym,va=sys.argv[1],sys.argv[2],int(sys.argv[3],16)
self={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1: self.setdefault(p[1],set()).add(p[0])
import pickle
for a,s in pickle.load(open(os.environ['S']+'/lanes/CB4/r/vt_leaf.pkl','rb')).items(): self.setdefault(s,set()).add(f'{a:08x}')
want=[l.split('\t') for l in open(sys.argv[4])] if len(sys.argv)>4 else []
for w in want: self.setdefault(w[2],set()).add(w[0])
x=open(os.environ['FABLE_EXE'],'rb').read()
rd=lambda a: struct.unpack_from('<I',x,a-0x400000)[0]   # .rdata: raw offset checked below
pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; oh=pe+24+struct.unpack_from('<H',x,pe+20)[0]
S=[struct.unpack_from('<4I',x,oh+40*i+8) for i in range(n)]
def rd(a):
    for vs,v,rs,rp in S:
        if v+0x400000<=a<v+0x400000+rs: return struct.unpack_from('<I',x,rp+a-0x400000-v)[0]
b=open(o,'rb').read(); _,ns,_,sp,nsy,_,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*nsy
def nm(i):
    r=b[sp+18*i:sp+18*i+18]
    return b[st+struct.unpack('<I',r[4:8])[0]:].split(b'\0',1)[0].decode() if r[:4]==b'\0\0\0\0' else r[:8].rstrip(b'\0').decode()
i=0; T=None
while i<nsy:
    v,sec=struct.unpack_from('<Ih',b,sp+18*i+8)
    if sec>0 and nm(i)==sym: T=(sec,v)
    i+=1+b[sp+18*i+17]
sec,off=T; h=struct.unpack_from('<8sIIIIIIHHI',b,20+40*(sec-1)); size=h[3]; R={}
for k in range(h[7]):
    v,s,t=struct.unpack_from('<IIH',b,h[5]+10*k); R[v]=nm(s)
bad=0; c=(size-off)//4
for k in range(c):
    a=rd(va+4*k); s=R.get(off+4*k); ad=self.get(s) or self.get((s or '').replace('??_E','??_G'))
    if not ad or f'{a:08x}' not in ad: bad+=1; print('  slot',k,s,ad,f'{a:08x}')
print(o.split('/')[-1],sym,'slots in object',c,'bad',bad,'| next word',f'{rd(va+4*c):08x}')
