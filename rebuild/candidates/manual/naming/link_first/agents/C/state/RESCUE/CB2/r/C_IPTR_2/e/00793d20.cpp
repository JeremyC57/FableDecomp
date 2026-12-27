// Leaf: ?SetPTarget@CTCUnholyPower@@AAEXXZ
// CTCUnholyPower::SetPTarget() -- clear the spell target, then take the owner's z-target (targeting component slot 33) when it is a live creature and the owner is the player creature
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00793D20, length 220 bytes (+ int3 padding). __fastcall, `ret`.
// Callees: CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor @ 0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10,
//          CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CThingCreatureBase*) @ 0x00668B60 (vtable 0x0123E7D8),
//          CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (interface 8, bitset word 0 bit 8:
//          `test ch,1`), the targeting component's slot 33 (+0x84), CThing::PeekPlayer @ 0x004C7A10.
// Label: the catalog says CTCDivineWrath, but the only caller is CTCUnholyPower::FrameUpdate (0x00795300, vtable
//        0x0126BFDC slot 9) and the CTCDivineWrath copy of this body is 0x0078E820; both classes share the PDB layout.
// Shape: `PTarget = CIntelligentPointer<...>()` -- the first temporary's constructor is inlined (base ctor, vtable,
//        SetPItem(0)), the second, converting one is the out-of-line copy
//        in a named block-scoped local (a temporary reuses the ctor's eax); both temporaries share the frame word with the
//        interface lookup key. The component is the one-ternary entry select, so it lands straight in ecx for the virtual.
// Layout: retail CTCUnholyPower sits 4 bytes below the PDB here: PTarget +0x6D (PDB +0x71, an odd-offset
//         CIntelligentPointer, so the pointer classes are pack(1)), IsZTargetting +0x75 (PDB +0x79). CPlayer::ZTargeting +0x20A.
// beh71 bind668 (2026-12-09): the out-of-line pointer constructor 0x00668B60 is the shared
// CIntelligentPointer<CThingCreatureBase>(CThingCreatureBase*) (FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE), Ego_r.pdb and
// FableWin.pdb ??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z; was the row-local made-up
// ??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z.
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
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CPlayer.h"
#include "engine/CTCUnholyPower.h"

void CTCUnholyPower::SetPTarget()
{
    {
        CIntelligentPointer<CThingCreatureBase> none;
        none.Set(0);
        PTarget = none;
    }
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
