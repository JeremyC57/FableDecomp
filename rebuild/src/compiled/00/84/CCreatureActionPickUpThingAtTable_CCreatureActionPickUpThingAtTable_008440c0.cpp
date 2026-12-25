// CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(CThingCreatureBase&, CThing&, const CCharString&, NCreatureMode::EMode) -- base CCreatureActionBase(owner, -1.0, 0.5, the owner's random animation of the given name, zeroed CSoundPair, 0, 0), the thing pointer, the last argument
// Leaf: ??0CCreatureAction_PickUpThingAtTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@W4EMode@NCreatureMode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008440C0, length 115 bytes (+ int3 padding). Vtable 0x012753E4.
// Callees: CCreatureActionBase::GetRandomAnimFromName @ 0x006924B0 (`__fastcall`: ecx owner, edx name), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*,
// float, float, CAnimationEntry*, const CSoundPair&, long, long) @ 0x00693B30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: the landed PutDownThingAtTable constructor (0x00842A20) with the thing as the SECOND argument and the animation name third; after the vtable
// store the CIntelligentPointer<CThing> member at +0xa8 is built from the thing (inline converting constructor: base ctor, its vtable
// 0x01238C6C, SetPItem), then the word at +0xb0.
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
#define FABLE_RETAIL_DRINK_FIXTURE_PASS27
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_Tankard.h"

CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(CThingCreatureBase& owner, CThing& thing, const CCharString& name, NCreatureMode::EMode mode)
    : CCreatureActionBase(owner, -1.0f, 0.5f, GetRandomAnimFromName(owner, name), CSoundPair(), 0, 0)
    , PThingToPickUp(&thing)
    , Mode(mode)
{
}
