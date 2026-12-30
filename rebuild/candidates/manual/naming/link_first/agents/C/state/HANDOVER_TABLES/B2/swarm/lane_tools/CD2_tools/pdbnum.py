"""pdbmod.py REGEX [N] : object file and the N neighbours of each PDB name that matches, from the section contributions (DBI stream) of FableWin.pdb and Ego_r.pdb. Run in a tree (reads ghidra_out/*_pdb_names.tsv)"""
import sys,struct,re,glob,bisect
S='SCRATCH/'
def streams(p):
    d=open(p,'rb').read(); assert d[:24]==b'Microsoft C/C++ MSF 7.00',d[:30]
    bs,_,_,ds,_,rp=struct.unpack_from('<6I',d,32); nb=(ds+bs-1)//bs; rb=struct.unpack_from('<%dI'%nb,d,rp*bs)
    D=b''.join(d[b*bs:b*bs+bs] for b in rb)[:ds]; n=struct.unpack_from('<I',D)[0]; sz=struct.unpack_from('<%dI'%n,D,4); o=4+4*n; R=[]
    for z in sz:
        z=0 if z==0xffffffff else z; k=(z+bs-1)//bs; R.append((z,struct.unpack_from('<%dI'%k,D,o))); o+=4*k
    return d,bs,R
def rd(d,bs,s): return b''.join(d[b*bs:b*bs+bs] for b in s[1])[:s[0]]
pat=re.compile(sys.argv[1]); N=int(sys.argv[2]) if len(sys.argv)>2 else 3
for nm,tsv in(('FableWin','fablewin_pdb_names'),('Ego_r','egor_pdb_names')):
    p=[x for x in glob.glob(S+'pdb/**/*.pdb',recursive=True) if x.endswith('/%s.pdb'%nm)][0]
    d,bs,R=streams(p); B=rd(d,bs,R[3]); ms,cs=struct.unpack_from('<II',B,24); o=64; M=[]
    while o<64+ms:
        e=B.index(b'\0',o+64); m=B[o+64:e].decode('latin1'); f=B.index(b'\0',e+1); M.append(m); o=(f+1+3)&~3
    c=64+ms; ver=struct.unpack_from('<I',B,c)[0]; C=[]
    for q in range(c+4,64+ms+cs-27,28):
        s,_,of,z,ch,mo,_=struct.unpack_from('<HHIIIHH',B,q); C.append((s,of,z,mo))
    base={'FableWin':0x178F000,'Ego_r':0x401000}[nm]; sec={'FableWin':2,'Ego_r':1}[nm]
    A=sorted((of+base,z,mo) for s,of,z,mo in C if s==sec); K=[a[0] for a in A]
    T=sorted((int(q[0],16),q[1]) for q in(l.rstrip('\n').split('\t') for l in open('ghidra_out/%s.tsv'%tsv,encoding='latin1')) if len(q)>1 and re.fullmatch('[0-9a-fA-F]+',q[0]))
    def mod(v):
        i=bisect.bisect(K,v)-1; return M[A[i][2]].split('\\')[-1] if i>=0 and v<A[i][0]+max(A[i][1],1) else '?'
    if T and T[0][0]<base: T=[(v+0x400000,n) for v,n in T] if False else T
    for i,(v,n) in enumerate(T):
        if pat.search(n):
            print('==',nm)
            for j in range(max(0,i-N),min(len(T),i+N+1)): print('  ','>' if j==i else ' ',sum(1 for k in range(j) if mod(T[k][0])==mod(T[j][0])) if abs(j-i)<=N else '','%08x'%T[j][0],mod(T[j][0]),T[j][1][:130])
