// CResourceWorld::ApplyFalloff() -- turns the closest listener distances of the place's cube (+0x4C) into attenuations, by the near and far distance at +0x44
// Leaf: ?ApplyFalloff@CResourceWorld@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36210, 13 bytes.
// Name: descriptive (libpk has no PDB or RTTI); the visitor CSoundRangeVisitor's name for it (libpk/CResourceLists.h). Callee: CAmbientCube::ApplyFalloff 0x00C458A0.
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_APPLYFALLOFF
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_SETORIGIN
#define FABLE_RETAIL_CRESOURCEWORLD_DISTANCE_RANGE
#include "libpk/CResourceLists.h"

void CResourceWorld::ApplyFalloff()
{
    m_cube.ApplyFalloff(m_distanceRange);
}
