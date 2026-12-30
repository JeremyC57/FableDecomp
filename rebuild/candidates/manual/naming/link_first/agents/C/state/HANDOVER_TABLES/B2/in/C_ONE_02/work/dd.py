"""dd.py ROW.. : stage object's own function beside Fable.exe, differing lines"""
import sys,difflib
from grade import *
import capstone
from capstone import *
st='w/C_ONE_02'
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',X,so+40*i) for i in range(struct.unpack_from('<H',X,pe+6)[0])]
def rd_(va,n):
    r=va-0x400000
    for nm,vs,v,rs,rp in secs:
        if v<=r<v+rs: return X[rp+r-v:rp+r-v+n]
md=Cs(CS_ARCH_X86,CS_MODE_32)
def dis(b,base):
    return ['%s %s'%(i.mnemonic,i.op_str) for i in md.disasm(b,base)]
rows=sys.argv[1:]; H=head(rows); N=new(st,rows); WT={x:d['right'] for x,d in D.items()}; R=evaluate(rows,H,N,WT)
for a in rows:
    me=R.get(a,{}).get('self')
    print('##',a,me and me[:90],R.get(a,{}).get('own'),(N[a]['err'] or '')[:800])
    if not me: continue
    b,rel=func(N[a],me); r=rd_(int(a,16),max(len(b),len(func(H[a],P[a+'#self'])[0] if func(H[a],P[a+'#self']) else b)))
    sy={o:s for o,t,s in rel}
    x=dis(b,0); y=dis(r,int(a,16))
    n=lambda s:re.sub(r'0x[0-9a-f]{5,}','ADR',re.sub(r'^(call|j\w+) 0x\w+',r'\1 T',re.sub(r'\[(0x)?0\]','[ADR]',s)))
    for l in difflib.unified_diff([n(s) for s in y],[n(s) for s in x],'retail','ours',lineterm='',n=2): print('  ',l)
