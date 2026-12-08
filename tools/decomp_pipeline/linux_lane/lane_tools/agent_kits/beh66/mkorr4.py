# mkorr4.py <spec.py> <out.cpp>: OpinionReactionRoot animation-update row: header comment + the BEH3 b2 preamble (+ extra defines) + body.
# spec.py defines NAME, ADDR, LEN, DOC (comment lines without the Leaf/Model lines), EXTRA (list of macro names), BODY.
import sys,re
spec={}; exec(open(sys.argv[1]).read(),spec)
tmpl=open('/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH3/batches/b2/src/00983110.cpp').read()
pre=tmpl[tmpl.index('#define '):tmpl.index('bool CAIStateGroup_OpinionReactionRoot::AngryPointUpdate()')]
ex=''.join('#define %s\n'%m for m in spec.get('EXTRA',[]))
pre=pre.replace('#include "fable_compiler.h"\n',ex+'#include "fable_compiler.h"\n',1)
leaf='?%s@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ'%spec['NAME']
doc=spec['DOC'].rstrip('\n')+'\n'
out=doc.split('\n',2)[0]+'\n'+('\n'.join(doc.split('\n')[1:2])+'\n' if doc.split('\n')[1].startswith('//  ') else '')
lines=doc.rstrip('\n').split('\n')
first=[l for l in lines if l.startswith('// CAIStateGroup') or l.startswith('//   ') and lines.index(l)==1]
txt=lines[0]+'\n'
i=1
while i<len(lines) and lines[i].startswith('//   ') and not lines[i].startswith('// Retail'): txt+=lines[i]+'\n'; i+=1
txt+='// Leaf: %s\n'%leaf+'\n'.join(lines[i:])+'\n'
txt+='// Identity: Ego_r.pdb + FableWin.pdb %s (private bool, thiscall); its address is in the Behaviours table initializer\n//   (row 0x01221D20).\n'%leaf
txt+='// Model: engine/CAIStateGroup_OpinionReactionRoot.h (_WIFEUPDATE + _THINGREACTINGTO, _REACTIONHANDLERS%s).\n'%spec.get('MODEL_EXTRA','')
txt+='// BEST AFTER runs/tfw (0x0097DCB0 respell): the call binds the PDB spelling that run makes the owner define.\n'
open(sys.argv[2],'w').write(txt+pre+spec['BODY'].lstrip('\n'))
