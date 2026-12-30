"""whichcall.py KIT LANE: for every used copy of HEAD's objects that differs from its home and that the kit replaces:
(1) the address that Fable.exe's own bytes give at the place where the row uses it, (2) the overloads of the name in the three PDB files, (3) the addresses that carry the same symbol in self_symbols.tsv / reloc_bindings.tsv"""
import sys,os,re,struct,collections
S=os.environ['S'];L=os.environ['L']+'/';K,Z=sys.argv[1:3];sys.path.insert(0,L+'x5');import fn
T=L+'tree/rebuild/oracles/';SY=collections.defaultdict(set);A={}
for l in open(T+'self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); SY[q[1]].add(q[0]); A[q[0]]=q[1]
BN=collections.defaultdict(set)
for l in open(T+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); BN[q[0]].add(q[1])
W=[]; sec=0
for l in open(L+Z+'/chkall.log'):
    if l.startswith('=='): sec='copies HEAD' in l; continue
    m=re.match(r'(\w{8}): \w{8}\s+(\w{8}|NOHOME)\s',l)
    if sec and m and 'USED by' in l: W.append((m[1],m[2],l.rstrip('\n')))
P={p:set(x.decode('latin1') for x in re.findall(rb'\?[A-Za-z0-9_@?$]{6,}',open(S+'/pdb/debug tlc/'+p+'.pdb','rb').read())) for p in('Ego_r','FableWin','Ego_d')}
def key(s):                                                     # the qualified name with template arguments, without access and parameters
    i=s.rfind('@@Q') if '@@Q' in s else -1; j=max(i,*(s.rfind(x) for x in('@@YI','@@YA','@@S','@@U','@@I','@@A')) if i<0 else (i,)); return s[:j+2] if j>0 else s
NM=dict(l.rstrip('\n').split('\t') for l in open(L+Z+'/names.tsv')); bad=0
print('row\tcopy at HEAD\taddress Fable.exe calls\tname there\tsymbols of this name in Ego_r/FableWin/Ego_d\taddresses with this symbol at HEAD\tresult')
def walk(r):
    p=L+Z+f'/obj/h/{r}.obj'; Q=[(A.get(r),int(r,16))]; at=collections.defaultdict(set); done=set()
    while Q:
        s,a=Q.pop()
        if not s or (s,a) in done or s.startswith('$'): continue
        done.add((s,a)); at[s].add(a); x=fn.fn(p,s)
        if not x: continue
        d,R=x; f=fn.rd(a,len(d)); q=bytearray(d); e=bytearray(f or b'')
        if len(e)<len(d): continue
        for o,_,t in R: q[o:o+4]=e[o:o+4]=b'\0'*4
        if q!=e: continue                                       # another body: its own calls cannot be read at these places
        for o,m,t in R:
            k=struct.unpack_from('<i',f,o)[0]; ad=struct.unpack_from('<i',d,o)[0]; Q.append((m,(k-ad+a+o+4 if t==20 else k-ad)&0xffffffff))
    return at
C={}
for r,h,l in W:
    at=C.setdefault(r,walk(r)); s=l.split('\t')[-1].split(' ')[-1]; s=next((x for x in at if x==s or x.startswith(s)),s)
    g=sorted('%08x'%a for a in at.get(s,())); ok=g==[h]; bad+=not ok; k=key(s)
    print(r,s,' '.join(g) or 'not read','; '.join(NM.get(x) or A.get(x,'no name') for x in g),'/'.join(str(sum(x.startswith(k) for x in P[q])) for q in P),' '.join(sorted(SY.get(s,set())|BN.get(s,set()))),'as given' if ok else 'LOOK, given '+h,sep='\t')
print('# copies',len(W),'to look at',bad)
