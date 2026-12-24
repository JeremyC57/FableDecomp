exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_1/mk.py').read())
def w(r,s): open(M+'e/'+r+'.cpp','w').write(s)
PRE='''#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeJackOfBladesDeath.h"
'''
w('008d6860','''// NCreatureMode::CModeJackOfBladesDeath::OnActivate() -- remember the thing's position (CThing::GetPos 0x004C73D0, copied member by member into StartPos +0x74)
//   and clear the timer (+0x80).
// Leaf: ?OnActivate@CModeJackOfBladesDeath@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6860, length 42 bytes. Slot 5 of the class table 0x01267DA8.
// Name: Ego_r.pdb 00817bc0 + FableWin.pdb 0284ca70. Members: Ego_r.pdb StartPos +0x74, Timer +0x80.
'''+PRE+'''namespace NCreatureMode {
void CModeJackOfBladesDeath::OnActivate()
{
    StartPos = GetParentThing().GetPos();
    Timer = 0;
}
}
''')
w('008d6890','''// NCreatureMode::CModeJackOfBladesDeath::OnDeactivate() -- when the death mode ends, the thing is killed for good (CThing::Kill(true) 0x004C9B80).
// Leaf: ?OnDeactivate@CModeJackOfBladesDeath@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6890, length 11 bytes. Slot 6 of the class table 0x01267DA8, the only table that holds it.
// Name: Ego_r.pdb 00817bf0 + FableWin.pdb 0284d1a0 (behind OnActivate in both, as in retail). Was the stand-in CClass_008d6890::vfunc_6.
'''+PRE+'''namespace NCreatureMode {
void CModeJackOfBladesDeath::OnDeactivate()
{
    GetParentThing().Kill(true);
}
}
''')
w('0073fbd0','''// NCreatureMode::CModeCarryingGenericBox::IsAllowingPlayerSpecialMovementMoves() const -- false: no special moves while a box is carried.
// Leaf: ?IsAllowingPlayerSpecialMovementMoves@CModeCarryingGenericBox@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073FBD0. Slot 9 of the class table 0x01267A54, the only table that holds it.
// Name: NAME_FBD0
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/NCreatureMode_CModeCarryingGenericBox.h"
namespace NCreatureMode {
bool CModeCarryingGenericBox::IsAllowingPlayerSpecialMovementMoves() const { return false; }
}
''')
A=open(M+'head/008d6aa0.cpp').read(); A=A[A.index('#define'):A.index('#include "engine/CTCCreatureModeManager.h"')]
B='#define FABLE_RETAIL_CMODEBASE_VIRTUALS\n#define FABLE_RETAIL_CMODESTANDBASE\n#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE\n'; assert B in A
w('008d6a80','''// NCreatureMode::CModeHitByEpicSpell::OnActivate() -- base activation, then suspend the parent creature's AI
// Leaf: ?OnActivate@CModeHitByEpicSpell@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6A80 (virtual, `ret`): CModeStandBase::OnActivate 0x008621A0 (qualified), then, when the parent thing's CClass type
//   (+0x10) is 1, CThingAICreature::SuspendAI 0x00833A10 (true, this). Slot 5 of the class table 0x01268498; the pair of the landed OnDeactivate 0x008D6AA0.
// Name: NAME_6A80
'''+A.replace(B,'')+'''#include "engine/NCreatureMode_CModeHitByEpicSpell.h"

namespace NCreatureMode {
void CModeHitByEpicSpell::OnActivate()
{
    CModeStandBase::OnActivate();
    if (ParentThing.GetType() == 1)
        ((CThingAICreature&)ParentThing).SuspendAI(true, this);
}
}
''')
G=open(M+'head/00741470.cpp').read(); G=G[G.index('#define'):G.index('const CAnimFilterBase&')]
w('00741480','''// NCreatureMode::CModeDrained::IsAllowingPlayerSpecialMovementMoves() const -- false: no special moves while the creature is drained.
// Leaf: ?IsAllowingPlayerSpecialMovementMoves@CModeDrained@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00741480. Slot 9 of the class table 0x01268234, the only table that holds it.
// Name: NAME_1480
'''+G+'''bool NCreatureMode::CModeDrained::IsAllowingPlayerSpecialMovementMoves() const { return false; }
''')
for r,k,n in (('0073fbd0','NAME_FBD0','FableWin.pdb 024b8e10 + Ego_r.pdb (public symbol, folded with the other `return false` functions)'),('008d6a80','NAME_6A80','Ego_r.pdb 00817e00 + FableWin.pdb 0286b0a0'),('00741480','NAME_1480','FableWin.pdb 024bdc00 + Ego_r.pdb (public symbol, folded with the other `return false` functions)')):
    f=M+'e/'+r+'.cpp'; t=open(f).read(); assert k in t; open(f,'w').write(t.replace(k,n))
import subprocess
t=subprocess.check_output(['git','show','origin/FullDecomp-C:rebuild/include/engine/NCreatureMode_CModeKnockedDown.h'],cwd='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2').decode(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
a='    virtual unsigned long GetType() const;\n'; assert t.count(a)==1
t=t.replace(a,a+'''#ifdef FABLE_RETAIL_CMODEKNOCKEDDOWN_GETANIMFILTER
    // Opt-in (account C, 2026-12-24, row 0x008664F0, which emits the class table 0x01267E78): slot 4, FableWin.pdb
    // ?GetAnimFilter@CModeKnockedDown@NCreatureMode@@UBEABVCAnimFilterBase@@XZ. Declaration only: an override adds no slot and no layout.
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x007408B0
#endif
''')
open(M+'inc/engine/NCreatureMode_CModeKnockedDown.h','w',newline='').write(t.replace('\n','\r\n') if crlf else t)
t=open(M+'head/008664f0.cpp',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; a='#define FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28'; assert t.count(a)==1
open(M+'e/008664f0.cpp','w',newline='').write(t.replace(a,a+nl+'#define FABLE_RETAIL_CMODEKNOCKEDDOWN_GETANIMFILTER'))
INC=A.replace(B,'')
for r in ('008d6860','008d6890'):
    f=M+'e/'+r+'.cpp'; t=open(f).read(); a=PRE[:PRE.index('#include')]; assert a+'#include "engine/CThing.h"\n' in t
    t=t.replace(a+'#include "engine/CThing.h"\n','''#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
''')
    open(f,'w').write(t)
for r in ('008d6860','008d6890'):
    f=M+'e/'+r+'.cpp'; t=open(f).read(); open(f,'w').write(t.replace('GetParentThing()','ParentThing').replace('#define FABLE_RETAIL_CMODEBASE_PARENTTHING\n',''))
f=M+'e/008d6a80.cpp'; t=open(f).read(); open(f,'w').write(t.replace('#define FABLE_RETAIL_CMODEBASE_PARENTTHING\n',''))
