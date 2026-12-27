"""slots.py: per open table: base chain from RTTI and the slots that differ from the direct base's table, with every name the oracles know for the slot address"""
import os,sys,re,struct,collections,glob
sys.path.insert(0,os.environ['L']+'/t'); import lib
D=os.environ['L']+'/v12/tb/'; H=glob.glob(os.environ['L']+'/v12/kt/head_*')[0]; d=lib.exe(); E=open(os.environ['FABLE_EXE'],'rb').read() if os.environ.get('FABLE_EXE') else None
SEC=d['s']; print(SEC[:4],file=sys.stderr)
import bisect
IMG={}
for s in SEC:
    IMG[s[1]]=s
def rd(v,n): return bytes(lib.rd(v,n))
def dw(v):
    try: return struct.unpack('<I',rd(v,4))[0]
    except Exception: return 0
tx=SEC[0]; tlo,thi=0x400000+tx[1],0x400000+tx[1]+tx[0]
istext=lambda v:tlo<=v<thi
# all tables
ro=[s for s in SEC if 0x400000+s[1]<=0x0122e0fc<0x400000+s[1]+max(s[0],s[2])][0]; lo=0x400000+ro[1]; n=min(ro[0],ro[2]) if ro[2] else ro[0]; blob=rd(lo,n&~3); w=struct.unpack('<%dI'%(len(blob)//4),blob); hi=lo+len(blob)
def nm(td):
    try: return rd(td+8,300).split(b'\0')[0].decode('latin1')
    except Exception: return ''
cls={}; loc={}
for i in range(len(w)-1):
    p=w[i]
    if lo<=p<hi and istext(w[i+1]):
        td=dw(p+12)
        if dw(p)==0 and td:
            s=nm(td)
            if s.startswith('.?A'): cls.setdefault(s,{})[dw(p+4)]=lo+4*(i+1); loc[lo+4*(i+1)]=p
def slots(t):
    r=[]
    while istext(dw(t)) and (not r or t not in loc): r.append(dw(t)); t+=4
    return r
def bases(t):
    p=loc.get(t); 
    if not p: return []
    c=dw(p+16); n=dw(c+8); a=dw(c+12); return [(nm(dw(dw(a+4*i))),dw(dw(a+4*i)+4),dw(dw(a+4*i)+8)) for i in range(n)]
N=collections.defaultdict(set)
for l in open(H+'/rebuild/oracles/reloc_bindings.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and istext(int(q[1],16) if re.fullmatch('[0-9a-f]{8}',q[1]) else 0): N[int(q[1],16)].add(q[0])
SS={}
for l in open(H+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if re.fullmatch('[0-9a-f]{8}',q[0]): SS.setdefault(int(q[0],16),q[1])
def name(v): return SS.get(v) or '/'.join(sorted(N.get(v,['(no name)']))[:3])
if __name__=='__main__':
    T=[]
    for l in open(D+'who.txt'):
        m=re.match(r'([0-9a-f]{8}) (\S+)',l)
        if m: T.append((int(m[1],16),m[2]))
    for t,c in T:
        b=bases(t); s=slots(t); print('%08x %s slots %d  bases: %s'%(t,c,len(s),' > '.join(re.sub(r'^\.\?A[VU]|@@$','',x[0])+('+%x'%x[2] if x[2] else '') for x in b[1:])))
        bt=None
        for x in b[1:]:
            if x[2]==0 and cls.get(x[0],{}).get(0): bt=slots(cls[x[0]][0]); bn=x[0]; break
        diff=[(i,v) for i,v in enumerate(s) if not bt or i>=len(bt) or bt[i]!=v]
        if len(diff)>40: print('   ',len(diff),'slots differ from',bn if bt else '-'); continue
        for i,v in diff: print('    %2d %08x %s%s'%(i,v,name(v)[:150],'' if v in SS else ' [no row]'))
