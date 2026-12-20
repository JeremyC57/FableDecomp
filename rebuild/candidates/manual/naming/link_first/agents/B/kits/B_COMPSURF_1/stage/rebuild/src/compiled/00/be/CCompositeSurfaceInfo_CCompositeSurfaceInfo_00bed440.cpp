// CCompositeSurfaceInfo::CCompositeSurfaceInfo() -- CBaseClass(), this vtable, then the Cache counted pointer zeroed by its inline constructor
// Leaf: ??0CCompositeSurfaceInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BED440, length 26 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0. Vtable 0x012A8154 = CCompositeSurfaceInfo.
// Identity: FableWin.pdb 0x02EE43F0 ??0CCompositeSurfaceInfo@@QAE@XZ; Ego_d.pdb lists it as a user (not compiler-generated) member.
// TU (B3, 2026-12-20): a header-inline ctor whose retail copy is this unit's pick-any COMDAT. FableWin.pdb emits it in
//   Engine_Primitive_Manager_Mesh_Base.obj right after CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces (index 14 / 15,
//   interleaved at first use), Ego_r.pdb has no out-of-line copy, and retail 0x00BED440 sits between that object's template COMDATs
//   0x00BED2A0 (CVectorMap<long, CCompositeSurfaceInfo>::LowerBound) and 0x00BED640 (pair<long, CCompositeSurfaceInfo>::operator=). So the
//   unit owned by 0x00BECBA0 produces it (the Option S thin-row pattern); it is included below with no code of its own. The row-local
//   user-written strong ctor (a NODUPLICATES home that the unit's identical pick-any copy would clash with) is withdrawn.
#include "../src/compiled/00/be/CEngineInternalPrimitiveMorphInfo_InitialiseCompositeSurfaces_00becba0.cpp"
