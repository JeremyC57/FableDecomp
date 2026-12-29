// CPhysicsMesh::PeekRoughProportionOfSphereContained(const CCharString& name, const C3DVector& position, float radius) const -- sum the rough contained proportion of the sphere over every containment volume registered under the name, clamped to [0, 1]
// Leaf: ?PeekRoughProportionOfSphereContained@CPhysicsMesh@@QBEMABVCCharString@@ABVC3DVector@@M@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6CA80, 149 bytes (+11 int3), thiscall `ret 0Ch`. Ego_r.pdb
//   `?PeekRoughProportionOfSphereContained@CPhysicsMesh@@QBEMABVCCharString@@ABVC3DVector@@M@Z`.
// Callees: CVectorMap<CCharString,C3DMeshVolume,CKeyPairCompareLess<..> >::UpperBound 0x00A6FCB0 and ::LowerBound
//   0x00A6FC40 (landed, entry pointer in eax), C3DMeshVolume::PeekRoughProportionOfSphereContained(const C3DVector&,
//   float) const 0x00A2E700 (`mov ecx,[ecx+4] ; jmp` into CContainmentVolume::PeekRoughProportionOfSphereContained
//   0x00A75340; the catalog's `_Cons_val<...>` label is propagated). Float pool: 0.0f 0x0122DEDC, 1.0f 0x0122DED8.
// Label: the manifest's "C3DMeshVolume_GetProportionInContainment" is descriptive; the body walks CPhysicsMesh::
//   ContainmentVolumes (+0x64), so it is the PDB's CPhysicsMesh::PeekRoughProportionOfSphereContained.
// Layout: as 0x00A6CA20 (ContainmentVolumes +0x64, 16-byte pair<CCharString, C3DMeshVolume> entries).
// Shape: `last = UpperBound(name); for (it = LowerBound(name); it != last; ++it) total += it->second.Peek(...)`
//   with the float total in the frame word the prologue's `push ecx` reserves (zeroed before the first call); the
//   clamp is two early returns `if (total < 0) return 0; if (total > 1) return 1; return total;` (`test ah,5 ; jp`
//   for the ordered <, `test ah,41h ; jne` for >).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CPHYSICSMESH_CONTAINMENTVOLUME
#define FABLE_RETAIL_C3DMESHVOLUME_SPHERETESTS
#define FABLE_RETAIL_CVECTORMAP_UPPERBOUND
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CPhysicsMesh.h"

typedef CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume> > TVolumeMap;
extern template TVolumeMap::const_iterator TVolumeMap::LowerBound(const CCharString&) const;   // 0x00A6FC40, only called here

float CPhysicsMesh::PeekRoughProportionOfSphereContained(const CCharString& name, const C3DVector& position, float radius) const
{
    float total = 0.0f;
    TVolumeMap::const_iterator last = ContainmentVolumes.UpperBound(name);
    for (TVolumeMap::const_iterator it = ContainmentVolumes.LowerBound(name); it != last; ++it)
        total += it->second.PeekRoughProportionOfSphereContained(position, radius);
    if (total < 0.0f)
        return 0.0f;
    if (total > 1.0f)
        return 1.0f;
    return total;
}