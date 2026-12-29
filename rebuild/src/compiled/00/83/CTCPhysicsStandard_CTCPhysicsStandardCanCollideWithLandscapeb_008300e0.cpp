// CThingAICreature::GetWanderWithInformation() const -- one of the flags of the creature (bit 3 of the byte at +0x1C8).
// Leaf: ?GetWanderWithInformation@CThingAICreature@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008300E0. Name: Ego_r.pdb and FableWin.pdb; the row stood before as CTCPhysicsStandard::CanCollideWithLandscape,
//   a label carried over from a function with the same bytes.
#define FABLE_RETAIL_CTHINGAICREATURE_GETWANDERWITHINFORMATION_DECL
#include "engine/CThingAICreature.h"

bool CThingAICreature::GetWanderWithInformation() const
{
    unsigned char flags = EnableCreatureAutoPlacing[0];             // the header keeps the group of one-bit flags as a byte
    flags >>= 3;
    flags &= 1;
    return flags;
}
