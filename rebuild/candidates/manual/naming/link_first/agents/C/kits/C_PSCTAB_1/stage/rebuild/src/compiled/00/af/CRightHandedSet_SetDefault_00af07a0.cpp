// CRightHandedSet::SetIdentity() -- reset the orientation: Up = (0, 0, 1), Forward = (0, 1, 0)
// Leaf: ?SetIdentity@CRightHandedSet@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF07A0, 96 bytes. Callers: the CParticleEmitter constructor 0x00AF0380, at 0x00AF057D and 0x00AF0585.
// Name (account C, 2026-12-27): FableWin.pdb (particle_emitter.obj, the object file of the caller) and Ego_d.pdb; "SetDefault" stood in no PDB.
// Shape: one 12-byte temporary per assignment (`Up = C3DVector(0,0,1)`); each float is stored as an immediate and read again as a dword.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SETIDENTITY
#include "engine/CRightHandedSet.h"

void CRightHandedSet::SetIdentity()
{
    Up = C3DVector(0.0f, 0.0f, 1.0f);
    Forward = C3DVector(0.0f, 1.0f, 0.0f);
}
