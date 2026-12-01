// CTCPhysicsStandard::RemoveIntersectingCreaturesFromList(std::vector<CThing*>& thing_list) const -- drop every thing the owner intersects
// Leaf: ?RemoveIntersectingCreaturesFromList@CTCPhysicsStandard@@IBEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00724240, 75 bytes, `ret 4`. Callees: STLport __find_if<CThing**, CIsCreatureIsIntersecting>
//   0x00724A90, remove_copy_if 0x00724A50, then the vector erase's memmove.
// NF561 (2026-11-30, F559-4: NF559's draft, one unit with its callees 0x00724A90 / 0x00724A50 respelled to their std:: selves; NF559 probe, NF556-4 reopened R499-2 row): onto engine/CTCPhysicsStandard.h (FABLE_RETAIL_CTCPHYSICSNAVIGATOR_MOVE_PASS27 declares the
//   protected const member) with the shared STLport vector and remove_if (stlport/position_algorithms.h FABLE_RETAIL_STLP_REMOVE_IF_INLINE,
//   remove_copy_if FABLE_RETAIL_STLP_REMOVE_COPY_IF); CIsCreatureIsIntersecting keeps HEAD's row-local model (no engine header).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_MOVE
#define FABLE_RETAIL_CTCPHYSICSSTANDARD_IMPULSE
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR
#define FABLE_RETAIL_CTCPHYSICSNAVIGATOR_MOVE_PASS27
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_REMOVE_IF_INLINE
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CWorld.h"
#include "engine/CTCPhysicsNavigator.h"
#include "stlport/position_algorithms.h"

class CIsCreatureIsIntersecting { public:              // 4 bytes (PDB)
    const CThing* Owner;                                // +0x00
    CIsCreatureIsIntersecting(const CThing& owner) : Owner(&owner) {}
    bool operator()(CThing* thing) const;               // 0x007249C0
};

void CTCPhysicsStandard::RemoveIntersectingCreaturesFromList(std::vector<CThing*>& thing_list) const
{
    thing_list.erase(std::remove_if(thing_list.begin(), thing_list.end(), CIsCreatureIsIntersecting(GetParentThing())), thing_list.end());
}
