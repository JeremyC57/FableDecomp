// Leaf: ??0CCreatureAction_CastWillReclaimUndeadFollower@@QAE@AAVCThingCreatureBase@@AAVCThingGameObject@@@Z
// CCreatureAction_CastWillReclaimUndeadFollower::CCreatureAction_CastWillReclaimUndeadFollower(CThingCreatureBase&, CThingGameObject&) -- will-spell combat action (action code 150, silent sound pair) holding the undead follower to reclaim, animation "WILL_CAST_FORCE_SPELL_DELIVER"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BC5E0, length 123 bytes, `ret 8`. Vtable 0x0127D5BC.
// Callees: CCombatActionBase::CCombatActionBase(owner, actionCode, const CSoundPair&) @ 0x00858030,
//          CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90,
//          CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation @ 0x008574D0
//          (manifest label "CTCInGameMenu::SetPDef" is propagated), CCharString::~CCharString @ 0x0099EAE0.
// Shape: the CSoundPair temporary zeroed from eax by its inline constructor; after the vtable store the
//   PUndeadFollower member (addressed once in edi) runs the out-of-line base constructor, its own vtable store
//   (CIntelligentPointer<CThingGameObject> 0x0127B4D8) and SetPItem(follower) -- an inline converting constructor;
//   then the scoped named animation string and the setter.
// Layout: Ego_r.pdb puts PUndeadFollower at +0x12c; the retail CCombatActionBase is 0x114 bytes, so it sits at +0x114.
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
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLRECLAIMUNDEADFOLLOWER_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillReclaimUndeadFollower.h"
CCreatureAction_CastWillReclaimUndeadFollower::CCreatureAction_CastWillReclaimUndeadFollower(CThingCreatureBase& owner, CThingGameObject& follower)
    : CCombatActionBase(owner, 150, CSoundPair())
    , PUndeadFollower(&follower)
{
    {
        CCharString name("WILL_CAST_FORCE_SPELL_DELIVER", -1);
        SetCombatAnimation(name);
    }
}
