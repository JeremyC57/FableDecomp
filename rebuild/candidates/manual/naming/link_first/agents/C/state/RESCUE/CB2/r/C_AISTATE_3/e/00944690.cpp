// CAIStateGroup_WorkSawingWood::OnReplace() -- give back the sawhorse action point, drop the right-hand item
// Leaf: ?OnReplace@CAIStateGroup_WorkSawingWood@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00944690, length 149 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3), CVectorMap::LowerBound @ 0x0040F020 (inlined
// GetInterface, type 0x2D), CTCUserActionPointBase::SetActionPointAsFree(long) @ 0x007FEF40 (manifest label
// "CTCCameraPointScriptedSpline::EditCyclePreviousKeyCamera" is propagated and rejected),
// CCharString::CCharString(const char*, long) @ 0x0099EBF0, CAIStateGroupBase::DestroyItem(const CCharString&)
// @ 0x008FD1B0, CCharString::~CCharString @ 0x0099EAE0.
//
// Shape: when the sawhorse is alive and an action point was taken (TookActionPoint +0x14 tested between the
// alive test and the lookup), the action-point component releases ActionPointIndex (+0x44); a lookup miss
// skips the release (the bool GetInterface is the `if`). Then the item in CARRY_SLOT_RIGHT_HAND is destroyed
// through a NAMED CCharString local in its OWN block (its address is re-formed with `lea` after the
// constructor); only the block scope lets the string share the single `push ecx` frame slot with the lookup
// key (at function scope the frame grows to `sub esp,8`).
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
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29   // DestroyItem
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

void CAIStateGroup_WorkSawingWood::OnReplace()
{
    if (IS_THING_ALIVE(PSawhorse) && TookActionPoint) {
        CTCUserActionPointBase* actionPoint;
        if (PSawhorse.Get()->GetTC(TCI_SINGLE_USER_ACTION_POINTS, &actionPoint))
            actionPoint->SetActionPointAsFree(ActionPointIndex);
    }
    {
        CCharString slot("CARRY_SLOT_RIGHT_HAND", -1);
        DestroyItem(slot);
    }
}
