"""callgraph.py [KIT..] : names from the calls. For every address of the kits whose name stands in no PDB name set (placeholder, made-up, or an instance), the functions of FableWin.exe that call the same named
functions and are called by the same named functions. E8 calls of both programs, the jump table of FableWin's incremental link resolved. Writes callgraph_names.tsv. Reads only.
FableWin is a debug build (nothing inlined), so it calls MORE than Fable.exe: a candidate must have ALL named calls and callers of Fable.exe that FableWin has at all; fewer other calls rank first."""
import sys,re,struct,collections
import numpy as np
from base import *
import fw
nn=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def key(s):                                     # name and scope without signature
    s=nn(s); m=re.match(r'(\?[^@].*?@@)',s); 
    if s.startswith('??$') or '?$' in s: return s
    return m[1] if m else s
AD={}; 
for l in open(HERE+'ADDR.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>9 and len(q[0])==8: AD[q[0]]=q
PDB=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_pdb_names.tsv','egod_carved_names.tsv'):
    if os.path.exists(W+'ghidra_out/'+f):
        for l in open(W+'ghidra_out/'+f,encoding='latin1'):
            for x in l.rstrip('\n').split('\t'):
                if x[:1] in '?_@': PDB.add(nn(x))
NAME={}
for k,v in P.items():
    if k.endswith('#self') and v: NAME[int(k[:8],16)]=v if isinstance(v,str) else v[0]
for (s,t),r in B.items():
    if int(t,16) not in NAME and nn(s) in PDB: NAME[int(t,16)]=s
for a,q in AD.items(): NAME[int(a,16)]=q[2]
def img(path):
    D=open(path,'rb').read(); pe=struct.unpack_from('<I',D,60)[0]; n=struct.unpack_from('<H',D,pe+6)[0]; so=pe+24+struct.unpack_from('<H',D,pe+20)[0]; b=struct.unpack_from('<I',D,pe+52)[0]
    return D,b,[struct.unpack_from('<8sIIII',D,so+40*i) for i in range(n)]
def calls(path,starts,sizes,ilt):
    """starts sorted: list of (caller index, target va)"""
    D,b,SEC=img(path); st=np.array(starts); sz=np.array(sizes); out=set(); T=set(starts)
    for nm,vs,rva,rs,rp in SEC:
        if not nm.startswith(b'.text'): continue
        x=np.frombuffer(D[rp:rp+rs],dtype=np.uint8); p=np.nonzero((x[:-5]==0xe8)|(x[:-5]==0xe9))[0]; e9=x[p]==0xe9; va=b+rva+p
        d=(x[p+1].astype(np.int64)|x[p+2].astype(np.int64)<<8|x[p+3].astype(np.int64)<<16|x[p+4].astype(np.int64)<<24); d=np.where(d>=2**31,d-2**32,d); t=va+5+d
        J=dict(zip(va[e9].tolist(),t[e9].tolist())) if ilt else {}
        i=np.searchsorted(st,va,side='right')-1; ok=(i>=0)&(va<st[np.maximum(i,0)]+sz[np.maximum(i,0)])
        for a,k,v,j in zip(va.tolist(),i.tolist(),t.tolist(),(ok).tolist()):
            if not j: continue
            if v in J and v not in T: v=J[v]
            if v in T and v!=starts[k]: out.add((starts[k],v))
    C=collections.defaultdict(set); U=collections.defaultdict(set)
    for a,v in out: C[a].add(v); U[v].add(a)
    return C,U
FN={}; FS={}
for l in open(W+'ghidra_out/fablewin_obj_functions.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)<7 or l[0]=='#': continue
    v=int(q[2],16); FS[v]=int(q[3]); FN[v]=q[6] or fw.NM.get(v,q[5])
for v,s in fw.NM.items():
    if v not in FN: FN[v]=s
fs=sorted(v for v in FN if v in FS); FC,FU=calls(S+'/pdb/debug tlc/FableWin.exe',fs,[FS[v] for v in fs],True)
rs=sorted(int(r['address'],16) for r in rd(W+'rebuild/manifest/functions.tsv')); rz=[min(b-a,20000) for a,b in zip(rs,rs[1:])]+[64]
RC,RU=calls(os.environ['FABLE_EXE'],rs,rz,False)
BYK=collections.defaultdict(set)
for v in fs: BYK[key(FN[v])].add(v)
print('FableWin functions',len(fs),'with calls',len(FC),'Fable.exe',len(rs),'named',len(NAME),flush=True)
kits=[x for x in sys.argv[1:] if x.startswith('C_')]; rows=[]
for a in ['00517650','00669df0','00850240']+[x[:8] for x in open(HERE+'uncovered.tsv') if re.match('[0-9a-f]{8}\t',x)]+[x for x in sys.argv[1:] if not x.startswith('C_')]:
    if a not in AD: AD[a]=[a,'','' if int(a,16) not in NAME else NAME[int(a,16)]]+['']*6+['C_ONE_xx']
for a,q in sorted(AD.items()):
    if not q[9].startswith('C_ONE') or (kits and q[9] not in kits): continue
    v=int(a,16); s=q[2]
    if (nn(s) in PDB and q[9]!='C_ONE_xx') or v not in RC and v not in RU: continue
    cal={key(NAME[x]) for x in RC.get(v,()) if x in NAME}; usr={key(NAME[x]) for x in RU.get(v,()) if x in NAME}
    cal={k for k in cal if k in BYK and len(BYK[k])<40}; usr={k for k in usr if k in BYK and len(BYK[k])<40}
    sc=collections.Counter()
    for k in cal:
        for c in {z for t in BYK[k] for z in FU.get(t,())}: sc[c]+=1
    for k in usr:
        for c in {z for t in BYK[k] for z in FC.get(t,())}: sc[c]+=1
    # a function that carries one of the calls itself is no candidate for its callee
    tot=len(cal)+len(usr); 
    if not sc: rows.append((a,q[9],s,'-','-','%d calls %d callers named, no function has one of them'%(len(cal),len(usr)),'no',0,tot)); continue
    m=max(sc.values()); C=[c for c in sc if sc[c]==m]
    ex=lambda c:len(FC.get(c,()))-sum(any(t in BYK[k] for t in FC.get(c,())) for k in cal)
    C.sort(key=lambda c:(ex(c),c)); 
    nc=sum(any(t in BYK[k] for t in FC.get(C[0],())) for k in cal); nu=sum(any(t in BYK[k] for t in FU.get(C[0],())) for k in usr)
    un='yes' if len(C)==1 and m==tot else 'yes, not all matched' if len(C)==1 else 'no (%d)'%len(C)
    rows.append((a,q[9],s,'%08x'%C[0],FN[C[0]],'%d of %d calls, %d of %d callers, %d other calls'%(nc,len(cal),nu,len(usr),ex(C[0])),un,m,tot))
open(HERE+'callgraph_names.tsv','w').write('address\tkit\tname now\tFableWin function\tits name\tmatched\tunique\n'+''.join('\t'.join(map(str,r[:7]))+'\n' for r in rows))
print(len(rows),collections.Counter(r[6].split(' (')[0] for r in rows))
