// CCreatureAction_DragonRoar::CCreatureAction_DragonRoar(CThingCreatureBase&, CThing&) -- base CCombatActionBase(owner, target, 250, GetSoundPair(owner, "SWORD_SWING")), then own vtable (0x012937EC)
// Leaf: ??0CCreatureAction_DragonRoar@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953300, length 87 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair @ 0x008561A0 (__fastcall, 8-byte class
// result through a hidden pointer), CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&)
// @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the landed GetSoundPair-constructor family (0x008C4F50) without a name setter: the literal converts implicitly to a
// CCharString temporary (re-addressed with `lea`), the CSoundPair result lands in a frame temporary and is passed by
// reference to the base; the string dies after the base call, then the vtable is stored. The string is modelled locally
// so the literal converts implicitly (fable_string.h has no defaulted length). `ret 8`: two arguments.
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONROAR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonRoar.h"
CCreatureAction_DragonRoar::CCreatureAction_DragonRoar(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 250, GetSoundPair(owner, "SWORD_SWING"))
{
}
