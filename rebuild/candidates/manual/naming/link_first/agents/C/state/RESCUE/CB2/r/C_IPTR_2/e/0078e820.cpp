// Leaf: ?SetPTarget@CTCDivineWrath@@AAEXXZ
// CTCDivineWrath::SetPTarget() -- clear the spell's target, then take the thing the caster is targeting (interface 8) when it is alive, of a targetable type and the caster is of the right type; Z-targeting follows the caster's player
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078E820, 220 bytes (plain `ret`).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10
// (CIntelligentPointer vtable 0x0123E7D8), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const @ 0x004365B0, the targeting
// component's virtual slot 33 (+0x84, the targeted thing; as CTCCarriedActionUseTrophy 0x007EDEE0), CIntelligentPointer<CThingCreatureBase>::
// CIntelligentPointer(CThingCreatureBase*) @ 0x00668B60 (out of line), CThing::PeekPlayer @ 0x004C7A10.
// Layout: Ego_r.pdb CTCDivineWrath PTarget +0x71 / IsZTargetting +0x79 sit at retail +0x6d / +0x75 (4 bytes lower; the pointer
// classes are `pack(1)`); retail CThing ThingTypeFlags +0x6c (PDB +0x7c), dead bit +0x91; the player's Z-targeting byte +0x20a
// (named descriptively).
// Shape: two assignments through a converting operator= (`SetPItem(other.GetPItem())`): from an inline CIntelligentPointer(0)
// temporary and, for the target, from an implicit conversion of a `const CThing*` local (`PTarget = target;` builds the
// out-of-line const-thing pointer temporary and re-addresses it with `lea ecx,[esp+8]`; an explicit
// `CIntelligentPointerConstThing(target)` functional cast reuses the ctor's returned this, `mov ecx,eax`); the targeting
// component is the one-ternary GetTC (straight into ecx for the virtual call).
// beh71 bind668 (2026-12-09): the out-of-line pointer constructor 0x00668B60 is the shared
// CIntelligentPointer<CThingCreatureBase>(CThingCreatureBase*) (FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE), Ego_r.pdb and
// FableWin.pdb ??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z; was the row-local made-up
// ??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z.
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
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CThingCreatureBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CPlayer.h"
#include "engine/CTCDivineWrath.h"

void CTCDivineWrath::SetPTarget()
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
