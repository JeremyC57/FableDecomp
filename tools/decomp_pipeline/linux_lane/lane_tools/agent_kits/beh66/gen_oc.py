# gen_oc.py <run> <spec.json>: CCombatSequence OnCreate rows on the uBA route. spec: [{addr, seq, seqhdr, actions:[[ActionClass, args]], amac:[macros], ahdr:[headers], note}]
import sys,json,re
A='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66'
R=sys.argv[1]; spec=json.load(open(sys.argv[2]))
defs=open(A+'/scratch/defs_common.txt').read(); incs=open(A+'/scratch/incs_common.txt').read()
for e in spec:
    a=e['addr']; head=open(f'{R}/orig/{a}.cpp').read().split('\n')
    com=[]
    started=False
    for l in head:
        if not l.startswith('//'):
            if started: break
            continue
        started=True
        if l.startswith('// Plan phase') or l.startswith('// Leaf:'): continue
        com.append(l)
    com=[l for l in com if not l.startswith('// Leaf:')]
    seq=e['seq']; leaf='?OnCreate@%s@@UAEXXZ'%seq
    out=[com[0], '// Leaf: '+leaf]+com[1:]
    out+=['// Agent BEH48 (2026-12-07, the CCombatSequence OnCreate pass, landing beh42 ruling 7): port onto the shared headers (the uBA route) --',
          '//   engine/%s.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE + _ACCESSORS: the protected FableWin.pdb'%e['seqhdr'],
          '//   GetCreature / GetTarget references and PushAction), engine/CCombatAction.h and %s.'%e['note'],
          '//   Was the row-local CCombatAction / CCombatSequenceBase / action-class models.']
    out+=e.get('extra',[])
    out+=['// Pick-any: FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA makes the emitted ReleaseData<CCombatActionBase> copy symeq to its owner 0x0085A640.']
    src='\n'.join(out)+'\n'+defs
    src+=''.join('#define %s\n'%m for m in e['amac'])
    src+='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640\n'
    src+='#define FABLE_RETAIL_CCOMBATSEQUENCEBASE\n#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS\n'
    src+='#define FABLE_RETAIL_%s_VIRTUAL_MODEL\n'%e['seqhdr'].upper()
    src+=incs+''.join('#include "engine/%s.h"\n'%h for h in e['ahdr'])
    src+='#include "engine/CCombatAction.h"\n#include "engine/%s.h"\n\nvoid %s::OnCreate()\n{\n    CCombatAction action;\n'%(e['seqhdr'],seq)
    for cls,args in e['actions']:
        src+='    action.CreatureAction.Reset(new %s(%s));\n    PushAction(action);\n'%(cls,args)
    src+='    CCombatSequenceBase::OnCreate();\n}\n'
    open(f'{R}/rows/{a}.cpp','w').write(src)
    print(a,'ok')
