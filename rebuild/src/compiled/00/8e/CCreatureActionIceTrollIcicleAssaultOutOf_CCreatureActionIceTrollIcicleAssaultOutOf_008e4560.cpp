// CCreatureAction_IceTrollIcicleAssaultOutOf::CCreatureAction_IceTrollIcicleAssaultOutOf(CThingCreatureBase& owner) -- the combat action for the owner: action code 150, an empty sound pair
// Leaf: ??0CCreatureAction_IceTrollIcicleAssaultOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E4560, 53 bytes, thiscall, `ret 4`. Vtable 0x012861EC.
// Identity (probable): it stores vtable 0x012861EC whose RTTI is .?AVCCreatureAction_IceTrollIcicleAssaultOutOf@@; the class is a TLC addition absent from Ego_r.pdb; the constructor signature is its combat-action siblings' (owner by reference); its caller is CModeIceTrollGroundSmashIcicleAssault::FrameUpdate 0x008DE7A0. The manifest's
//   "CCombatAction_GenericResponseToDecapitation" is propagated across byte-identical bodies.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030.
// Shape (family M184, representative 0x0066A560): the landed combat-action constructor 0x008CBD50 -- the CSoundPair()
//   temporary zeroed through one register before the pushes, then this class's vtable. Speed TU.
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
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_IceTrollIcicleAssaultOutOf.h"
CCreatureAction_IceTrollIcicleAssaultOutOf::CCreatureAction_IceTrollIcicleAssaultOutOf(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 150, CSoundPair())
{
}
