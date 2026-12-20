// C3DMeshVolume::IsContainingPartOfSphere(const C3DVector& centre, float radius) const -- whether the convex volume contains any part of the sphere: forwards to ConvexVolume (CCountedPointer<CContainmentVolume> at +4)
// Leaf: ?IsContainingPartOfSphere@C3DMeshVolume@@QBE_NABVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2E730, 8 bytes: mov ecx,[ecx+4] ; jmp CContainmentVolume::IsContainingPartOfSphere (0x00A754A0), the arguments left in place.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?IsContainingPartOfSphere@C3DMeshVolume@@QBE_NABVC3DVector@@M@Z (public const); the landed caller 0x00A6CA20
//   (CPhysicsMesh) binds this spelling here. The callee spelling is the PDB's CContainmentVolume::IsContainingPartOfSphere (its row still defines a
//   CContainmentVolume_Methods stand-in: group 4, alias-covered). Same shape as the landed twin C3DMeshVolume::IsContainingPoint 0x00A2E710.
//   Was the shared stand-in ?Run@T@@QAEXXZ (89 rows, a strong duplicate).
#define FABLE_RETAIL_C3DMESHVOLUME_SPHERETESTS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CCONTAINMENTVOLUME_SPHERETESTS
#include "engine/C3DMeshVolume.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DVector.h"

bool C3DMeshVolume::IsContainingPartOfSphere(const C3DVector& centre, float radius) const
{
    return ConvexVolume->IsContainingPartOfSphere(centre, radius);
}
