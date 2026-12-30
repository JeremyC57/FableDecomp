// Leaf: ?SetPTarget@CTCUnholyPower@@AAEXXZ
// CTCUnholyPower::SetPTarget() -- clear the spell target, then take the owner's z-target (targeting component slot 33) when it is a live creature and the owner is the player creature
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00793D20, length 220 bytes (+ int3 padding), plain `ret`.
// Callees: CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor @ 0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10,
//          CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CThingCreatureBase*) @ 0x00668B60 (vtable 0x0123E7D8),
//          CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (interface 8, bitset word 0 bit 8:
//          `test ch,1`), the targeting component's slot 33 (+0x84), CThing::PeekPlayer @ 0x004C7A10.
// Label: the catalog says CTCDivineWrath, but the only caller is CTCUnholyPower::FrameUpdate (0x00795300, vtable
//        0x0126BFDC slot 9) and the CTCDivineWrath copy of this body is 0x0078E820; both classes share the PDB layout.
// Shape: both assignments go through a temporary built from the pointer (`PTarget = 0;`, `PTarget = target;`): the first constructor is
//        expanded, the second one is the out-of-line 0x00668B60; the component lands straight in ecx for the virtual call.
// Layout: retail CTCUnholyPower sits 4 bytes below the PDB here: PTarget +0x6D (PDB +0x71, an odd-offset
//         CIntelligentPointer, so the pointer classes are pack(1)), IsZTargetting +0x75 (PDB +0x79). CPlayer::ZTargeting +0x20A.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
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
#include "engine/CTCUnholyPower.h"

void CTCUnholyPower::SetPTarget()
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
