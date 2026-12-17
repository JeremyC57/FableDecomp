// C3DMesh2::CanRelocateData(long) const: slot 2 of C3DMesh2's CMovableResource vftable (retail RTTI 0x0129DEF0); the mesh data may move
// unless LockedFromMemoryRelocation (+0xE5, Ego_r.pdb +0xED less the 8-byte resource prefix) is set.
// Leaf: ?CanRelocateData@C3DMesh2@@UBE_NJ@Z
// Naming (PLAN5 agent A, E3): was a stand-in member (?CanRelocateData@C3DMesh2_Retail@@QAE_NJ@Z) on a local model; now the override declared
// in engine/C3DMesh2.h behind FABLE_RETAIL_C3DMESH2_CANRELOCATEDATA (the HELPERPOINTS branch, prefix of the landed 0x00A8A5F0).
#include "fable_compiler.h"
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESH2_HELPERPOINTS
#define FABLE_RETAIL_C3DMESH2_CANRELOCATEDATA
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
#include "engine/C3DMesh2.h"

bool C3DMesh2::CanRelocateData(long) const
{
    return !LockedFromMemoryRelocation;
}
