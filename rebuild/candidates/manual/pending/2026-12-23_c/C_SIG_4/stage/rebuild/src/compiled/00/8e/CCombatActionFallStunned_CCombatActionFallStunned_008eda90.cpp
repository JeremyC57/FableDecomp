// CCombatAction_FallStunned::CCombatAction_FallStunned(CThingCreatureBase&, CThingCreatureBase*, const CCharString&) -- fall-stunned combat action: base (owner, the thing or else the owner, action code 250, empty sound pair), then the animation name, defaulting when empty
// Leaf: ??0CCombatAction_FallStunned@@QAE@AAVCThingCreatureBase@@PAV1@ABVCCharString@@@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; the owner is a reference and the other creature a CThingCreatureBase pointer (it is
//   null-tested: stays a pointer). Was
//   ??0CCombatAction_FallStunned@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EDA90, 176 bytes incl. padding (`ret 0Ch`). Own vtable 0x012880E4.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30,
//          CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (manifest "CTCInGameMenu::SetPDef" is propagated),
//          CBasicString<char>::operator==(const char*) @ 0x004115A0, CCharString(const char*, long) @ 0x0099EBF0 / dtor @ 0x0099EAE0.
// Data: "" @ 0x0122D70E, the default animation name @ 0x0127717C.
// Shape: the thing defaults to the owner (`other ? other : &owner`); the empty test is the natural `if (animationName == "")`
//          with the inline CCharString::operator==(const char*) whose null-block arm is `if (strcmp(text, "") == 0)
//          return true; return false;` (VC7.1 branches off the 1-byte repe cmpsb flags); the default name is a
//          temporary whose address is taken again for the SetCombatAnimation push, as in retail.
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_FallStunned.h"
CCombatAction_FallStunned::CCombatAction_FallStunned(CThingCreatureBase& owner, CThingCreatureBase* other, const CCharString& animationName)
    : CCombatActionBase(owner, *(other ? other : &owner), 250, CSoundPair())
{
    if (animationName == "")
        SetCombatAnimation("RESPONSE_GENERIC_HIT_BACK_KNOCKDOWN");
    else
        SetCombatAnimation(animationName);
}
