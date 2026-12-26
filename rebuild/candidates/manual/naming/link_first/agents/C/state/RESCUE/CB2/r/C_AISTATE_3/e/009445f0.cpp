// CAIStateGroup_WorkSawingWood::OnActivate() -- claim a free action point on the sawhorse, else terminate
// Leaf: ?OnActivate@CAIStateGroup_WorkSawingWood@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009445F0, length 154 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3), CVectorMap::LowerBound @ 0x0040F020 (inlined
// GetInterface, type 0x2D = bit 13 of the presence word at +0x24), CTCUserActionPointBase::IsActionPointFree
// @ 0x007FEBF0, CTCUserActionPointBase::GetFreeActionPoint(creature, pos*, rhset*, index*) @ 0x007FEDE0,
// CAIStateGroupBase::Terminate @ 0x008FCF40 (manifest label "CXMVPlaybackInfo" is propagated and rejected).
//
// Shape: one `&&` chain -- IS_THING_ALIVE(PSawhorse) (two GetPItem calls), then the third GetPItem feeds the
// bool-returning GetInterface (its bit test is the third `je fail`), then the action-point component (kept in
// esi) is asked whether a point is free and to reserve it into ActionPointPos (+0x1d), ActionPointRHSet
// (+0x29) and ActionPointIndex (+0x44) for the brain's creature. Success sets TookActionPoint (+0x14) and
// returns; any failure clears it and terminates the state group. The creature is a named local taken before
// the reservation call (retail loads PBrain->PCreature before the address pushes; inline it moves between them).
// The class is packed to 1 byte: PSawhorse stands at +0x15.
// Class (account C, 2026-12-26): on engine/CAIStateGroup_WorkSawingWood.h, engine/CAIBrain.h and engine/CTCUserActionPointBase.h; the name and its access are the PDBs'.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_CLASS
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_WORKSAWINGWOOD_ACTIONPOINTRHSET
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_WorkSawingWood.h"
#include "engine/CAIBrain.h"
#include "engine/CTCUserActionPointBase.h"

// IS_THING_ALIVE(ptr): the pointer is set and the thing's dead bit (+0x91 bit 0) is clear (inlined).
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThingObject>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}

void CAIStateGroup_WorkSawingWood::OnActivate()
{
    CTCUserActionPointBase* actionPoint;
    if (IS_THING_ALIVE(PSawhorse) && PSawhorse.Get()->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &actionPoint)
        && actionPoint->IsActionPointFree()) {
        CThing& creature = GetCreature();
        if (actionPoint->GetFreeActionPoint(creature, ActionPointPos, ActionPointRHSet, ActionPointIndex)) {
            TookActionPoint = true;
            return;
        }
    }
    TookActionPoint = false;
    Terminate();
}
