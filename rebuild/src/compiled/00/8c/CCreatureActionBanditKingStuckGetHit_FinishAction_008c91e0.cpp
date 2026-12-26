// CCreatureAction_BanditKingStuckGetHit::FinishAction() -- base FinishAction; restart the creature on a CCreatureAction_BanditKingUnstuck (code 150); kill the still-alive stuck weapon thing and clear its pointer
// Leaf: ?FinishAction@CCreatureAction_BanditKingStuckGetHit@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C91E0, 217 bytes (224 with padding), virtual FinishAction.
// Callees: CCombatActionBase::FinishAction 0x00859A20, CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CCombatActionBase::CCombatActionBase(owner, code, sound) 0x00858030 under the inlined CCreatureAction_BanditKingUnstuck
//   ctor (vtable 0x01281D9C, rtti-vtables.tsv; bool +0x115 = true), CThingCreatureBase::SetCurrentAction 0x006644F0,
//   ~CCombatActionBase 0x0062E900 (manifest "~CTCLightningOrb" is propagated), CThing::Kill 0x004C9B80,
//   CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / dtor 0x00A01C10 (vtable 0x01238C6C).
// Layout: retail CCombatActionBase is 0x114 bytes (landed 0x008C5370); the stuck thing pointer is this class's +0x114.
// Shape: the 0x118-byte action temporary sits above the zeroed CSoundPair, whose 8 bytes the later clear-pointer temporary
//   reuses; the clear is the landed "assign through a stack CIntelligentPointer" shape (0x008C99C0).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_CREATURE_CTOR_INLINE
#define FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGUNSTUCK
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BanditKingStuckGetHit.h"
#include "engine/CCreatureAction_BanditKingUnstuck.h"
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CCreatureAction_BanditKingStuckGetHit::FinishAction()
{
    CCombatActionBase::FinishAction();
    PCreature->SetCurrentAction(CCreatureAction_BanditKingUnstuck(*PCreature.Get()));
    if (IS_THING_ALIVE(PStuckEffect)) {
        PStuckEffect->Kill(true);
        PStuckEffect = 0;
    }
}
