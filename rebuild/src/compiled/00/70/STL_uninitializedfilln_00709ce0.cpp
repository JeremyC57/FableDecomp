// std::__uninitialized_fill_n(pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>* first, unsigned int n, const pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet>& x, const __false_type&) -- copy-construct n (mesh info, texture morph set) pairs into raw storage at first and return first + n
// Retail: Fable.exe (TLC, VC7.1) @ 0x00709CE0, 66 bytes, __fastcall (first ecx, n edx; x and the empty tag on the stack, `ret 8`).
// Callers: one, 0x00709E03 -- the vector's _M_insert_overflow 0x00709D60 (the vector CTCHeroAttachableAppearanceModifiers::
//   GetMeshesAndMorphSets fills; its landed push_back 0x00709E60 is the same TU).
// Element: 24 bytes -- NGraphicAppearance::CMeshInfo (Ego_r.pdb: long Index, float SizeX, the PrimaryMesh bitfield; three
//   dwords) then CEngineTextureMorphSet (its CArray<CEngineTextureMorph>, a 12-byte STLport vector copied by the
//   out-of-line copy constructor 0x005BBDF1). STLport's memberwise pair copy constructor, as the landed push_back.
// Label: catalog "vector<unsigned __int64>::_Ufill" is propagated across the byte-identical-shaped STLport helpers.
// Shape: STLport 4.6 __uninitialized_fill_n verbatim (`for (; __n > 0; --__n, ++__cur) _Construct(&*__cur, __x);`, unsigned
//   n so `jbe`), the placement new keeping its null test (`test esi,esi ; je`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005b9641/respell/00709ce0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@IU12@@std@@YIPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@0@PAU10@IABU10@ABU__false_type@0@@Z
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
template MeshEntry* __fastcall __uninitialized_fill_n(MeshEntry*,unsigned,const MeshEntry&,const __false_type&);
}
