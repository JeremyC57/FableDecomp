// CCreatureAction_JackShotFloat::CCreatureAction_JackShotFloat(CThingCreatureBase*, CThing*, const CCharString&) -- base CCombatActionBase(owner, thing, 250, GetSoundPair(owner, "SWORD_SWING")), then the given animation name
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00976F30, length 99 bytes (+ int3 padding). Vtable 0x012978A4.
// Model: rebuild/include/engine/CCreatureAction_JackShotFloat.h is the flattened PDB layout and sits high against the bytes (CCombatActionBase is 0x12c bytes in the PDB, 0x114 in retail: retail containers are 12 bytes), so `this` is a local model with the retail offsets.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair @ 0x008561A0 (`__fastcall`, hidden-pointer CSoundPair),
// CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30, CCharString::~CCharString
// @ 0x0099EAE0, CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0.
// Shape: the landed two-argument combat-action family (0x008C4F50): the literal converts implicitly (re-addressed with `lea`), the
// string temporary dies after the base constructor, then the vtable store and the name reference forwarded to the setter (`ret 0Ch`).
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
#define FABLE_RETAIL_CCREATUREACTION_JACKSHOTFLOAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_JACKSHOTFLOAT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JackShotFloat.h"
CCreatureAction_JackShotFloat::CCreatureAction_JackShotFloat(CThingCreatureBase& owner, CThingCreatureBase& thing, const CCharString& animationName)
    : CCombatActionBase(owner, thing, 250, GetSoundPair(owner, "SWORD_SWING"))
{
    SetCombatAnimation(animationName);
}
