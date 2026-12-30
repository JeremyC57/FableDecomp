import sys,glob,os,collections,re
sys.path.insert(0,'SCRATCH/lanes/CB3/nc6/ai'); import cmpo
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
N='SCRATCH/lanes/CB3/nc6/';Y='??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z'
md=Cs(CS_ARCH_X86,CS_MODE_32);G=collections.defaultdict(list)
def show(b,r):
    m={a:(x,t) for a,x,t in r}
    for i in md.disasm(b,0):print('   %3x %-8s %s %s'%(i.address,i.mnemonic,i.op_str,' '.join(str(v) for k,v in m.items() if i.address<=k<i.address+i.size)))
H=cmpo.fns('SCRATCH/lanes/CB3/nv/vtp/C_NCURE_6/n/00660dd8.obj')[Y];print('HOME',len(H[0]));show(*H)
for o in sorted(glob.glob(N+'o33/*.obj')):
    d=cmpo.fns(o);q=d.get(Y);G[q].append(os.path.basename(o)[:8]) if q else print('NONE',o)
for q,l in G.items():print('COPY',len(q[0]),len(l),' '.join(l));show(*q)
