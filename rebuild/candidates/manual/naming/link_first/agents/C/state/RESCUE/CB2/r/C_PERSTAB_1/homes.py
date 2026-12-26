import re,glob,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_1/'; W=S+'wt_cb2_h/rebuild/src/compiled/'
sys.argv=['x']; exec(open(R+'gen.py').read().split('for a in (sys.argv')[0])
P={p:open(S+'research/pdbnames/%s.txt'%p,errors='replace').read() for p in('Ego_r','FableWin')}
LN={p:[l for l in P[p].split('\n') if l.startswith('?TransferBinaryIn@?$CPersistTraits@W4')] for p in P}
H={'00e258a0':'00e257c0','00e75920':'00e75840','00e75ad0':'00e759f0','00eb6680':'00eb65a0','00eb6830':'00eb6750','00f2d5b0':'00f2d4d0','00cdcb50':'00cdca70','00cdceb0':'00cdcdd0'}
def mang(T):
    if '::' not in T: return 'W4%s@@'%T
    n,c,e=T.split('::'); return 'W4%s@%s@%s@@'%(e,c,n)
m=open(glob.glob(W+'*/*/*_007ad7f0.cpp')[0]).read(); body=m[m.index('extern "C" void* __cdecl memcpy'):m.index('#include "engine/EScriptingStateGroups.h"')]
nn=[]
for a,c in H.items():
    T,hd,tr,df=C[c]; M=mang(T); sym='?TransferBinaryIn@?$CPersistTraits@%s@@QAEXAAVCMemoryDataInputStream@@AA%s@Z'%(M,M)
    have=[p for p in P if any(sym.startswith(l) and len(l)>=min(len(sym),100) for l in LN[p])]; nn.append((a,sym)); s=T.split('::')[-1]
    old=open(src(a)).read(); ob=[x for x in old.split('\n') if x.startswith('// Retail bytes:')][0]
    t='''// CPersistTraits<%s>::TransferBinaryIn(CMemoryDataInputStream&, %s&) -- binary persist read of one 4-byte enum: inlined CDataInputStream::Read, ReadWithSrcChunkOverflow @ 0x00993CA0 when the chunk runs out
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, oracle length 129 bytes, `ret 8` (traits `this` unused).
// Identity: the only call in Fable.exe is the binary-load arm of CPersistContext::Transfer<%s> 0x%s; %s
//   this exact symbol. The row had no name before (a free function with the address in its name).
%s
// Body: the generic template body (the shape of engine/CPersistTraits.h FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY): a local filled by the
//   inline CDataInputStream::Read and copied to the output.
// Model: the landed row's own CMemoryDataInputStream method view, as the landed row 0x007AD7F0 has it (its inline range predicate gives retail's
//   exit-tail order; the shared header's Read orders the tails the other way), with the generic template body written as this T's member specialisation.
'''%(s,s,sym,a.upper(),s,c.upper(),{2:'Ego_r.pdb and FableWin.pdb name',1:'%s.pdb names'%(have+[''])[0],0:'NO PDB'}[len(have)],ob)
    d=(NS if NS==df else [])+['FABLE_RETAIL_CDATAOUTPUTSTREAM']+[x for x in df if x not in NS]
    t+='#include "fable_compiler.h"\n'+''.join('#define %s\n'%x for x in d)+'#include "engine/CDataOutputStream.h"\n#include "engine/CPersistTraits.h"\n'+body
    t+=''.join('#include "%s"\n'%x for x in hd)+'\ntemplate <> void CPersistTraits<%s>::TransferBinaryIn(CMemoryDataInputStream& stream, %s& value)\n{\n    %s number;\n    stream.Read(&number, sizeof(number));\n    value = number;\n}\n'%(T,T,T)
    open(R+'e/%s.cpp'%a,'w').write(t); print(a,have,sym[:150])
