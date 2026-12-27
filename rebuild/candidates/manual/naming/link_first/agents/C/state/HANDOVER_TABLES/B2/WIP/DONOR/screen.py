"""screen.py ROW...: loops of the FableWin.exe counterpart that begin with a constant test (the macro for the scope of loop variables), next to the landed text"""
import sys,struct,re,glob,bisect; S='@SCRATCH@'; sys.path.insert(0,S+'/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb'); import msf
from capstone import *
D=S+'/pdb/debug tlc/'; W=S+'/wt_cb3/rebuild/src/compiled/'
class X:
    def __init__(s,p):
        s.e=open(p,'rb').read(); pe=struct.unpack_from('<I',s.e,60)[0]; k=struct.unpack_from('<H',s.e,pe+6)[0]; s.b=struct.unpack_from('<I',s.e,pe+52)[0]; h=pe+24+struct.unpack_from('<H',s.e,pe+20)[0]; s.s=[struct.unpack_from('<IIII',s.e,h+40*j+8) for j in range(k)]
    def rd(s,a,n):
        for vs,v,rs,r in s.s:
            if v<=a-s.b<v+max(vs,rs): return s.e[r+a-s.b-v:][:n]
        return b''
F=X(D+'FableWin.exe'); R=X(S+'/dl/game/Fable The Lost Chapters/Fable.exe'); ns,out,read=msf.streams(D+'FableWin.pdb'); d=read(3); rec=struct.unpack_from('<H',d,20)[0]; P=read(rec); N={}; A={}; p=0
while p+4<=len(P):
    l,t=struct.unpack_from('<HH',P,p)
    if t==0x110e:
        o,s=struct.unpack_from('<IH',P,p+8); n=P[p+14:P.index(b'\0',p+14)].decode('latin1')
        if 0<s<=len(F.s): a=F.b+F.s[s-1][1]+o; N[n]=a; A.setdefault(a,n)
    p+=l+2
K=sorted(A); md=Cs(CS_ARCH_X86,CS_MODE_32)
def nm(a):
    for _ in range(3):
        if a in A and F.rd(a,1)!=b'\xe9': return A[a]
        c=F.rd(a,5)
        if c[:1]==b'\xe9': a=(a+5+struct.unpack_from('<i',c,1)[0])&0xffffffff
        else: break
    return A.get(a,'')
for r in sys.argv[1:]:
    f=glob.glob(W+'%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))
    if not f: print(r,'no source'); continue
    t=open(f[0],errors='replace').read(); m=re.search(r'^// Leaf: *(\?\S+)',t,re.M); lf=m[1] if m else None
    if not lf or lf not in N:
        c=[l.split('\t') for l in open(S+'/wt_cb3/rebuild/candidates/manual/naming/status/NAMES.tsv',errors='replace') if l.startswith(r)]; lf=c[0][1] if c else lf
    if r=='00ef3f00': lf='?Main@CLeader@CPersonalScript_EmptyScript@NScript@@EAEXXZ'
    if lf not in N: print(r,'NOT IN FableWin.pdb',lf); continue
    a=N[lf]
    while F.rd(a,1)==b'\xe9': a=(a+5+struct.unpack_from('<i',F.rd(a,5),1)[0])&0xffffffff
    e=K[bisect.bisect_right(K,a)]; I=list(md.disasm(F.rd(a,min(e-a,30000)),a)); H=[]; back=0; ret=0
    for i,x in enumerate(I):
        if x.mnemonic=='xor' and x.op_str.split(', ')[0]==x.op_str.split(', ')[-1] and I[i+1].mnemonic=='je' and I[i+2].mnemonic=='jmp' and int(I[i+1].op_str,16)==I[i+2].address+I[i+2].size: H.append(x.address)
        if x.mnemonic=='jmp' and x.op_str.startswith('0x') and int(x.op_str,16)<x.address: back+=1
        if x.mnemonic=='call' and x.op_str.startswith('0x') and nm(int(x.op_str,16))=='?Return@TRetVoid@@QAEXXZ': ret+=1
    q=t[t.rfind('\n// '):] ; body=re.sub(r'//[^\n]*','',t); inc='#include' in body and '::' not in lf
    calls=[]; at={}; ra=int(r,16)
    for x in md.disasm(R.rd(ra,12000),ra):
        if x.mnemonic=='call' and x.op_str.startswith('0x'): calls.append(int(x.op_str,16)); at.setdefault(int(x.op_str,16),[]).append('%08x'%x.address)
        if x.mnemonic=='int3': break
    c=lambda z:calls.count(z)
    print('\t'.join(map(str,(r,'%08x'%a,e-a,len(H),' '.join('%08x'%h for h in H),back,ret,len(re.findall(r'if *\(false\)',body)),len(re.findall(r'\bfor *\(',body)),len(re.findall(r'\bwhile *\(',body)),body.count('_Fail_Val.Return'),body.count('inline_depth'),' '.join(at.get(0xe241b0,[])+at.get(0xef7ab0,[])) or 'no',' '.join(at.get(0x6e7b80,[])) or 'no',c(0x4aa840),c(0x6e7ab0),'natural only' if c(0xe241b0)+c(0xef7ab0) else 'yes',lf[:90]))),flush=True)
