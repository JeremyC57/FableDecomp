// public: void __thiscall CVectorMap<long, class CCompositeSurfaceInfo, class CKeyPairCompareLess<long, class CCompositeSurfaceInfo>>::Update(void)
// Leaf: ?Update@?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF9A0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x00BEF5C0, which fixes T; T from
//   CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0 (P1, landed). landed binding from 0x00BECBA0 is sort<pair<long,CCompositeSurfaceInfo>*>; exact
//   spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x00BECBA0 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_ADDSURFACE
#define FABLE_RETAIL_CCOMPOSITESURFACEINFO_SETCURRENTMORPH
#define FABLE_RETAIL_CCOMPOSITESURFACECACHE_SETCURRENTMORPH
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SWAP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CCompositeSurfaceInfo.h"
#include "engine/CVectorMap.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
#include "engine/CVectorMap.h"
template void CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >::Update();
