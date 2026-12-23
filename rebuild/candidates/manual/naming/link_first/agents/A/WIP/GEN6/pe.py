import os,struct,re
EXE=os.environ['FABLE_EXE']; W=os.environ['W']; L=os.environ['L']; S=os.environ['S']
d=open(EXE,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; oz=struct.unpack_from('<H',d,pe+20)[0]
base=0x400000; secs=[]
for i in range(n):
    o=pe+24+oz+40*i; nm=d[o:o+8].rstrip(b'\0').decode(); vs,va,rs,raw=struct.unpack_from('<IIII',d,o+8); secs.append((nm,base+va,vs,raw,rs))
def off(v):
    for nm,va,vs,raw,rs in secs:
        if va<=v<va+rs: return raw+v-va
def rd(v,k): o=off(v); return d[o:o+k] if o is not None else b''
def u32(v): b=rd(v,4); return struct.unpack('<I',b)[0] if len(b)==4 else None
SELF={}; ST={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2: SELF[p[0]]=p[1] or (p[3] if len(p)>3 else ''); ST[p[0]]=p[2]
tx=[s for s in secs if s[0]=='.text'][0]
T0,T1=tx[1],tx[1]+tx[4]
_calls=None
def calls():
    global _calls
    if _calls is None:
        import collections
        _calls=collections.defaultdict(list); b=d[tx[3]:tx[3]+tx[4]]
        for m in re.finditer(rb'[\xe8\xe9]',b):
            i=m.start()
            if i+5<=len(b):
                t=T0+i+5+struct.unpack_from('<i',b,i+1)[0]
                if T0<=t<T1: _calls[t].append((T0+i,b[i]))
    return _calls
def absrefs(v):
    pat=struct.pack('<I',v); out=[]; j=d.find(pat)
    while j>=0:
        for nm,va,vs,raw,rs in secs:
            if raw<=j<raw+rs: out.append((nm,va+j-raw))
        j=d.find(pat,j+1)
    return out
import sys
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import census_pairs as CP
CAT=CP.catalog(W)
ROWS=sorted(int(a,16) for a in CAT)
import bisect
def fn(v):
    i=bisect.bisect_right(ROWS,v)-1; return '%08x'%ROWS[i]
