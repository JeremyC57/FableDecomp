// CCreatureAction_BeetleLand::CCreatureAction_BeetleLand(CThingCreatureBase&) -- base CCombatActionBase(owner, 0, zeroed CSoundPair), own vtable (0x01299734, rtti-vtables.tsv), then the animation name "LAND"
// Leaf: ??0CCreatureAction_BeetleLand@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00982C70, length 96 bytes.
// NF181 (2026-11-20, q11740): creature by reference (Ego_r.pdb 0x009A3280 + FableWin.pdb 0x02C809F0
//   ??0CCreatureAction_BeetleLand@@QAE@AAVCThingCreatureBase@@@Z); was the pointer form.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literal "LAND"), CCombatActionBase::SetCombatAnimation
// @ 0x008574D0 (manifest label "CTCInGameMenu::SetPDef" is propagated; the landed combat-action shells name it so),
// CCharString::~CCharString @ 0x0099EAE0
// Shape: the sound pair is built zeroed on the stack by its inline constructor (register-zeroed stores before the
// base call), the vtable store sits between the base call and the scoped CCharString (a named local in its own
// block: a bare temporary would reuse the constructor's returned pointer, GOTCHAS), the name is destroyed before
// `this` is returned.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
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
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BeetleLand.h"
CCreatureAction_BeetleLand::CCreatureAction_BeetleLand(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 0, CSoundPair())
{
    {
        CCharString name("LAND", -1);
        SetCombatAnimation(name);
    }
}
