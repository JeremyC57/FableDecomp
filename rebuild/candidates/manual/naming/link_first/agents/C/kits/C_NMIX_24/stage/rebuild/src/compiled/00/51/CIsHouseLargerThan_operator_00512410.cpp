// CIsHouseLargerThan::operator()(const CThingBuilding*, const CThingBuilding*) -- sort predicate: true when both houses have a sim definition and a's house size (+0x44) is greater than b's
// Leaf: ??RCIsHouseLargerThan@@QBE_NPBVCThingBuilding@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00512410, 292 bytes (`ret 8`).
// Callees: CThingBuilding::PeekPSimDefinition() 0x0082D2D0 (CDefPointer returned through the hidden pointer, four times);
//   the def's virtual slot 1 (+4) when a temporary drops the last reference.
// Shape: the `a && b` test keeps both PeekPSimDefinition temporaries alive to the end of the full expression, so VC7.1 tracks
//   them with the ebx construction flags (1, 3) and destroys them in reverse order; the second pair of temporaries lives in the
//   dead argument slots. A pointer that has given back its definition is set to 0.
#define FABLE_RETAIL_CTHINGBUILDING_PEEKSIMDEF
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "engine/CThing.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingBuilding.h"
#include "engine/CIsHouseLargerThan.h"

bool CIsHouseLargerThan::operator()(const CThingBuilding* a, const CThingBuilding* b) const
{
    if (a->PeekPSimDefinition().Get() && b->PeekPSimDefinition().Get())
        return a->PeekPSimDefinition()->LiveSpaces > b->PeekPSimDefinition()->LiveSpaces;
    return false;
}
