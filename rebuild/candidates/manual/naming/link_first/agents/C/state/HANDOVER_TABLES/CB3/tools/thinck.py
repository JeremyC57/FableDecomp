# thinck.py OBJ ADDR NAME...: the function NAME in OBJ against Fable.exe at ADDR: bytes with the relocated words masked, and per relocation the exe target with its landed name and the object's name
import sys,os,struct
sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']; import decl_check as DC, re
b=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
SEC=[(struct.unpack_from('<I',b,o+i*40+12)[0]+0x400000,struct.unpack_from('<I',b,o+i*40+16)[0],struct.unpack_from('<I',b,o+i*40+20)[0]) for i in range(n)]
def rd(a,k):
    for v,s,r in SEC:
        if v<=a<v+s: return b[r+a-v:r+a-v+k]
S={}
for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv'): c=l.split('\t'); S[c[0]]=c[1]
def ck(obj,a,N,quiet=0):
    if not os.path.exists(obj): return 'NOOBJ'
    sc,sy=DC.read(obj); K=DC._key(sc); i=[K[k] for k in K if k[2]==N]
    if not i: return 'NOT DEFINED; in object: '+' '.join(sorted({str(k[2]) for k in K if str(k[2]).startswith(N[:4])}))[:300]
    s=sc[i[0]]; d=bytearray(next(s[k] for k in ('data','raw','bytes') if k in s)); x=bytearray(rd(int(a,16),len(d))); R=[]
    for of,j,ty in s['rel']:
        t=struct.unpack_from('<I',x,of)[0]; t=(t+int(a,16)+of+4)&0xffffffff if ty==20 else t; R.append('%s %08x %s | %s'%('CALL' if ty==20 else 'DATA',t,S.get('%08x'%t,'?')[:70],sy[j]['name'][:90])); d[of:of+4]=x[of:of+4]=b'\0'*4
    while d and d[-1] in(0xcc,0x90): d.pop()
    return ('EQ %d'%len(d) if bytes(d)==bytes(x[:len(d)]) else 'NEQ %d'%len(d))+''.join('\n      '+r for r in R)
if __name__=='__main__':
    for a,N in zip(sys.argv[2::2],sys.argv[3::2]): print(a,N,ck(sys.argv[1],a,N))
