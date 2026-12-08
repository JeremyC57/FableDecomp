# gen_oc46.py <run> <spec.json>: CCombatSequence OnCreate rows on the uBA route (BEH44 gen_oc, BEH48 form). spec: [{addr, seq, seqhdr, pre:[lines],
#   body:[lines], amac:[macros], ahdr:[headers], hdrline, was, extra:[comment lines]}]
import sys,json
A='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66'
R=sys.argv[1]; spec=json.load(open(sys.argv[2]))
defs=open(A+'/scratch/defs_common.txt').read(); incs=open(A+'/scratch/incs_common.txt').read()
for e in spec:
    a=e['addr']; seq=e['seq']
    out=e['head']+['// Leaf: ?OnCreate@%s@@UAEXXZ'%seq]+e['ident']
    out+=['// Port (agent BEH55, 2026-12-07, run uOC; landing beh45 ruling 1, the uLC2 binders): onto the shared headers (the BEH44 uBA route) --',
          '//   engine/%s.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb'%e['seqhdr'],
          '//   GetCreature / GetTarget references and ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z), engine/CCombatAction.h and %s.'%e['hdrline'],
          '//   Was: %s.'%e['was']]
    out+=e.get('extra',[])
    out+=['// Pick-any: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted ReleaseData<CCombatActionBase> copy symeq to its owner 0x0085A640.']
    src='\n'.join(out)+'\n'+defs
    src+=''.join('#define %s\n'%m for m in e['amac'])
    src+='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640\n'
    src+='#define FABLE_RETAIL_CCOMBATSEQUENCEBASE\n#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS\n'
    src+='#define FABLE_RETAIL_%s_VIRTUAL_MODEL\n'%e['seqhdr'].upper()
    src+=incs+''.join('#include "%s"\n'%h for h in e['ahdr'])
    src+='#include "engine/CCombatAction.h"\n#include "engine/%s.h"\n\nvoid %s::OnCreate()\n{\n'%(e['seqhdr'],seq)
    src+=''.join('    %s\n'%l for l in e['body'])+'}\n'
    open(f'{R}/rows/{a}.cpp','w').write(src); print(a,'ok')
