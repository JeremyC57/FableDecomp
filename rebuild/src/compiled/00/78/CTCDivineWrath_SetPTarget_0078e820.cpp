// Leaf: ?SetPTarget@CTCDivineWrath@@AAEXXZ
// CTCDivineWrath::SetPTarget() -- clear the spell's target, then take the thing the caster is targeting (interface 8) when it is alive, of a targetable type and the caster is of the right type; Z-targeting follows the caster's player
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078E820, 220 bytes (plain `ret`).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10
// (CIntelligentPointer vtable 0x0123E7D8), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const @ 0x004365B0, the targeting
// component's virtual slot 33 (+0x84, the targeted thing; as CTCCarriedActionUseTrophy 0x007EDEE0), CIntelligentPointer<CThingCreatureBase>::
// CIntelligentPointer(CThingCreatureBase*) @ 0x00668B60 (out of line), CThing::PeekPlayer @ 0x004C7A10.
// Layout: Ego_r.pdb CTCDivineWrath PTarget +0x71 / IsZTargetting +0x79 sit at retail +0x6d / +0x75 (4 bytes lower; the pointer
// classes are `pack(1)`); retail CThing ThingTypeFlags +0x6c (PDB +0x7c), dead bit +0x91; the player's Z-targeting byte +0x20a.
// Shape: both assignments go through a temporary built from the pointer (`PTarget = 0;`, `PTarget = target;`): the first constructor is
// expanded, the second one is the out-of-line 0x00668B60; the component lands straight in ecx for the virtual call.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CTCTargetingBase.h"
#include "engine/CPlayer.h"
#include "engine/CTCDivineWrath.h"

void CTCDivineWrath::SetPTarget()
{
    PTarget = 0;
    IsZTargetting = false;
    const CTCTargetingBase* targeting;
    if (GetParentThing().PeekTC(TCI_TARGETING, &targeting)) {
        CThing* target = targeting->GetPTargetedThing();
        if (target && !target->IsDead() && (target->GetTypeFlags() & 8) && (GetParentThing().GetTypeFlags() & 0x20)) {
            PTarget = static_cast<CThingCreatureBase*>(target);
            IsZTargetting = GetParentThing().PeekPlayer().IsZTargeting();
        }
    }
}
