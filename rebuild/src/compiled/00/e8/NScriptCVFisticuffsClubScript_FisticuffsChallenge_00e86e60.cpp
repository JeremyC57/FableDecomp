// CV_FisticuffsClubScript::FisticuffsChallenge() -- with both fighters under an is-alive predicate, set them on each other, wait until either drops below the minimum fighter health (or the fight is otherwise called), then call them off and make them allies again
// Leaf: ?FisticuffsChallenge@CV_FisticuffsClubScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E86E60, 449 bytes (464 with padding), plain `ret`.
// Callees: CScriptThing(const CScriptThing&) 0x004ABE90, CPredicate_And<CIsThingAlive, CIsThingAlive>(const A&, const B&)
//   0x00E24760, CScriptBase::SetPredicate 0x00CB7920, ~CIsThingAlive 0x00E241B0, CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; through the interface (+0x40) NewScriptFrame (slot 7), GetHealth (slot 264), GiveThingBestEnemyTarget
//   (slot 451), ClearThingBestEnemyTarget (slot 452), EntitySetThingAsAllyOfThing (slot 599),
//   EntityUnsetThingAsAllyOfThing (slot 600); the script def global 0x0143E90C.
// Shape: `SetPredicate(CIsThingAlive(a) && CIsThingAlive(b))` -- the inline operator&& builds the CPredicate_And in place
//   (operands built right to left), whose user-written empty destructor stores both vtables (0x012E1B70, base 0x012C2FF4).
//   The script-def global is read into a named local ahead of each GetHealth call (retail keeps it in ebx).
// Layout (retail = Ego_r.pdb - 0x14): FightFinished +0x4f, HeroPaidEntryFee +0x52, SFighterOne +0x64, SFighterTwo +0x70.
//   CScriptDef: FC_MinimumFighterHealth at retail +0x5e0 (PDB +0x63c; the retail def is smaller ahead of it).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_FisticuffsClubScript.h"
#include "engine/fable_script_def_global.h"
#include "engine/CPredicate_And.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
using namespace NScript;

void NScript::CV_FisticuffsClubScript::FisticuffsChallenge()
{
    SetPredicate(CIsThingAlive(SFighterOne) && CIsThingAlive(SFighterTwo));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->GiveThingBestEnemyTarget(SFighterOne, SFighterTwo);
    Game->GiveThingBestEnemyTarget(SFighterTwo, SFighterOne);
    Game->EntityUnsetThingAsAllyOfThing(SFighterOne, SFighterTwo);
    Game->EntityUnsetThingAsAllyOfThing(SFighterTwo, SFighterOne);
    while (!FightFinished) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        const CScriptDef* def = pGlobalScriptDef.Get();
        if (Game->GetHealth(SFighterOne) < def->FC_MinimumFighterHealth) {
            if (IsActiveThreadTerminating())
                return;
            FightFinished = true;
        }
        def = pGlobalScriptDef.Get();
        if (Game->GetHealth(SFighterTwo) < def->FC_MinimumFighterHealth) {
            if (IsActiveThreadTerminating())
                return;
            FightFinished = true;
        }
        if (HeroPaidEntryFee) {
            if (IsActiveThreadTerminating())
                return;
            FightFinished = true;
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->ClearThingBestEnemyTarget(SFighterOne);
    Game->ClearThingBestEnemyTarget(SFighterTwo);
    Game->EntitySetThingAsAllyOfThing(SFighterOne, SFighterTwo);
    Game->EntitySetThingAsAllyOfThing(SFighterTwo, SFighterOne);
}
