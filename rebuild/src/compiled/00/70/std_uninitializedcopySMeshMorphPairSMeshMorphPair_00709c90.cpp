// std::__uninitialized_copy<SMeshMorphPair*,SMeshMorphPair*>(first, last, result, const __false_type&) -- placement-copy [first, last) of (mesh info, texture morph set) pairs into raw storage, return the end of the built range
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00709C90, length 70 bytes (+ int3 padding). `__fastcall` (/Gr algorithm TU):
//         first in ecx, last in edx, result + the tag reference on the stack, `ret 8`.
// Callees: CArray<CEngineTextureMorph>::CArray(const CArray&) @ 0x005BBDF1 (the 20-byte-element vector copy, out of line;
//          its manifest label "CExpressionSet::Add" is propagated).
// Identity: the manifest label `_Move<CMusicSetEntry*,CMusicSetEntry*>` is propagated across a byte-identical body. Both
//   callers sit in vector<pair<CMeshInfo, CEngineTextureMorphSet>>::_M_insert_overflow (0x00709D60), which
//   CTCHeroAttachableAppearanceModifiers::GetMeshesAndMorphSets (Ego_r.pdb `?GetMeshesAndMorphSets@...@@QBEXAAV?$vector
//   @U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@...`) reaches from its inline push_back
//   (call site 0x00707C83). Element: NGraphicAppearance::CMeshInfo (12 bytes: Index, SizeX, PrimaryMesh:1) followed by
//   CEngineTextureMorphSet (Morphs, a CArray<CEngineTextureMorph> = retail 12-byte STLport vector of 20-byte morphs).
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, __false_type)` (`for (; first != last; ++first, ++cur)
//   _Construct(&*cur, *first)`, placement new keeps its null test, return cur); STLport's pair has an explicit
//   memberwise copy constructor: CMeshInfo copies as three dwords, the morph set through its member's copy constructor.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005b9641/respell/00709c90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@PAU12@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
typedef pair<NGraphicAppearance::CMeshInfo,CEngineTextureMorphSet> MeshEntry;
typedef vector<MeshEntry> Meshes;
template<> vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>&);
template MeshEntry* __fastcall __uninitialized_copy(MeshEntry*,MeshEntry*,MeshEntry*,const __false_type&);
}
