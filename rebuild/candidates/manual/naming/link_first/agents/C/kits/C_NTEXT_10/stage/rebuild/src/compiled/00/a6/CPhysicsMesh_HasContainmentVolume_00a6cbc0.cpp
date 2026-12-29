// CPhysicsMesh::HasContainmentVolume(const CCharString& name) const -- true when the containment-volume map holds an entry keyed by the name
// Leaf: ?HasContainmentVolume@CPhysicsMesh@@QBE_NABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6CBC0, 75 bytes (+5 int3), thiscall `ret 4`. Ego_r.pdb
//   `?HasContainmentVolume@CPhysicsMesh@@QBE_NABVCCharString@@@Z`.
// Callees: CVectorMap<CCharString,C3DMeshVolume,CKeyPairCompareLess<..> >::LowerBound 0x00A6FC40 (landed, entry
//   pointer in eax), CBasicString<char>::operator< 0x00429950 (behind the inline CCharString::operator<).
// Label: the manifest's "C3DMeshVolume_HasVolume" is descriptive; the body searches CPhysicsMesh::ContainmentVolumes
//   (+0x64), so it is the PDB's CPhysicsMesh::HasContainmentVolume.
// Layout: as 0x00A6CA20 (ContainmentVolumes +0x64: STLport vector start +0x64, finish +0x68; 16-byte entries).
// Shape: the inline CVectorMap::Find of engine/CVectorMap.h (FABLE_RETAIL_ATMOS_MAP_CONST_FIND) -- `i = LowerBound(key); e = end();
//   if (i == e || key < i->first) return e; return i;` with end() read once into esi after the call, and the key compare the inline
//   CCharString::operator< of the landed LowerBound 0x00A6FC40 (equal data -> false, null left -> true, null right ->
//   false, else the out-of-line data compare) -- then `Find(name) != end()`:
//   the map's finish is read again after the search.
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
#define FABLE_RETAIL_CPHYSICSMESH_HASCONTAINMENTVOLUME
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_ATMOS_MAP_CONST_FIND
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CPhysicsMesh.h"

typedef CVectorMap<CCharString, C3DMeshVolume, CKeyPairCompareLess<CCharString, C3DMeshVolume> > TVolumeMap;
extern template TVolumeMap::const_iterator TVolumeMap::LowerBound(const CCharString&) const;   // 0x00A6FC40, only called here

bool CPhysicsMesh::HasContainmentVolume(const CCharString& name) const
{
    return ContainmentVolumes.Find(name) != ContainmentVolumes.end();
}
