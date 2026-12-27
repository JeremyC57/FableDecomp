R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
a='00deb000'; G='#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31\n'
t=open(R+'e/%s.cpp'%a).read(); z=t.replace(G,'')
w=lambda k,x: open(R+'var/%s.%s.cpp'%(a,k),'w').write('//@ /O2 /Oy /W3\n'+x)
i=z.index('\nvoid NScript::')+1; j=z.index('\n}\n',i)+3; own=z[i:j]
f=z.index('#include "engine/CQ_RansomVictimScript.h"'); 
pub='#define private public\n#define protected public\n'
C='NScript::CQ_RansomVictimScript::CVictimsBrother'
E1='void EmitOwn(%s* p) { p->DealWithHeroHittingMe(); }\n'%C
E2='void (%s::*EmitPtr)() = &%s::DealWithHeroHittingMe;\n'%(C,C)
def x(own_,pre='',post=''): return z[:f]+pub+z[f:i]+pre+own_+post+z[j:]
w('iE1',x('inline '+own,'',E1)); w('iE2',x('inline '+own,'',E2)); w('iP1',x('inline '+own,E1)); w('iP2',x('inline '+own,E2)); w('nE1',x(own,'',E1))
# own function first in the file: the release and the implicit destructor after it
M='CScriptGameResourceObjectMovieBase'
w('iM',x('inline '+own,'void FirstUse() { %s m; }\n'%M,E1)); w('iN',x('inline '+own,'',E1+'void LastUse() { %s m; }\n'%M))
