// CVectorMap<long, CCompositeSurfaceInfo>::LowerBound(const long& key) -- binary search of the sorted 16-byte entries for the first entry whose key is not below `key`
// Leaf: ?LowerBound@?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@QAEPAU?$pair@JVCCompositeSurfaceInfo@@@std@@ABJ@Z
// Retail: Fable.exe @ 0x00BED2A0, 70 bytes, thiscall `ret 4`, no callees.
// Identity (B3, 2026-12-20): the CVectorMap<long, CCompositeSurfaceInfo> member, not CSkeletalMorph's. Retail's callers are
//   CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0 (on CompositeSurfaces, +0x10) and
//   CEnginePrimitiveManagerMeshBase::GetComposedTexture 0x00BEBED0 (on its CVectorMap<long, CCompositeSurfaceInfo>& argument), and
//   /OPT:NOICF keeps one body per instantiation. Ego_r.pdb's object listing puts the member in Engine_Primitive_Manager_Mesh_Base.obj
//   (0x00AA53A0, "CVectorMap<long,CCompositeSurfaceInfo,...>::LowerBound") under the ICF-folded public name of
//   CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph>, which the landed row had taken. FableWin.pdb 0x02EE60A0 spells the same
//   member non-const with the Dinkumware iterator; with the STLport vector (retail) the iterator is the entry pointer, the spelling the
//   landed 0x00BEBED0 binds. The row-local CVectorMap / pair / CSkeletalMorph models are withdrawn for engine/CVectorMap.h.
// Body: engine/CVectorMap.h's out-of-line LowerBound (the STLport len/half walk), explicitly instantiated (pick-any).
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "engine/CCompositeSurfaceInfo.h"
#include "engine/CVectorMap.h"

template CVectorMap<long, CCompositeSurfaceInfo>::iterator CVectorMap<long, CCompositeSurfaceInfo>::LowerBound(const long&);
