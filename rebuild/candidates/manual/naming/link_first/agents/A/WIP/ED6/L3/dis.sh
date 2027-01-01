# dis.sh OBJ SYM ADDR : disassembly of the object's function beside Fable.exe (diff)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6
python3 - "$@" <<'P'
import os,sys,struct,difflib
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
import capstone
E=open(next(p for p in (os.environ.get('FABLE_EXE') or '',S+'/Fable.exe',S+'/wine/Fable.exe') if p and os.path.exists(p)),'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(n)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SEC:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
F=funcs(A[1]); k=next(k for k in F if A[2] in k); s,b,R=F[k]; va=int(A[3],16); ln=int(A[4],16) if len(A)>4 else len(b)
c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
NM={}
for l in open(S+'/wt_ed2/rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.split('\t')
    if len(q)>1: NM[q[0]]=q[1][:60]
def d(code,rel,lab):
    o=[]
    for i in c.disasm(code,0):
        t=i.op_str
        nm=next((x for z,x in rel if i.address<=z<i.address+i.size),None)
        if i.mnemonic=='call' and rel is not L0: t=nm[:60] if nm else t
        elif i.mnemonic=='call' and i.bytes[0]==0xe8: t=NM.get('%08x'%((va+int(t,16))&0xffffffff),t)
        if i.mnemonic[0]=='j': t='.'
        elif nm and i.mnemonic!='call': t='[reloc]'
        o.append('%s %s'%(i.mnemonic,t))
    return o
L0=[]
a=d(bytes(b),R,1); r=d(rd(va,ln),L0,0)
for l in difflib.unified_diff(r,a,'retail','obj',lineterm='',n=4): print(l)
P
