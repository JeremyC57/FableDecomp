// std::vector::_M_insert_overflow(SMeshMorphPair* position, const SMeshMorphPair& x, const __false_type&, unsigned int fill_len, bool atend) -- grow the (mesh info, texture morph set) pair vector and insert fill_len copies of x
// Retail: Fable.exe (TLC, VC7.1) @ 0x00709D60, 249 bytes, `ret 0x14`.
// Label correction: catalog "Vector_Reallocate_CMusicSetEntry" -> STLport 4.x
//   vector<pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> >::_M_insert_overflow, reached from the inline
//   push_back in CTCHeroAttachableAppearanceModifiers::GetMeshesAndMorphSets (the callers of the landed
//   __uninitialized_copy 0x00709C90 name the element; 24 bytes: the 0x2AAAAAAB / `sar edx,2` divide).
// Element: CMeshInfo (Index, SizeX, PrimaryMesh:1; three dwords) + CEngineTextureMorphSet (a CArray<CEngineTextureMorph>
//   = retail 12-byte STLport vector with an out-of-line copy constructor 0x005BBDF1).
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x00709C90, __uninitialized_fill_n 0x00709CE0,
//   CArray copy constructor 0x005BBDF1, the range destroy 0x005BC29E (an identical-COMDAT-folded copy from the /Os
//   module).
// Shape: STLport `_M_insert_overflow` (see 0x006FC6A0): len = size + max(size, fill_len) via the const-ref `max`,
//   allocate, copy the head, construct one element in place (pair's memberwise copy: three dwords, then the morph array
//   copy constructor) or fill_n, copy the tail unless atend, _M_clear, _M_set. The empty `__false_type` tags are homed
//   in the high argument slot; the tag-taking callees are same-TU noinline stand-ins.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-ins (real bodies: 0x00709C90, 0x00709CE0, 0x005BC29E).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005b9641/respell/00709d60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@IAEXPAU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@2@ABU32@ABU__false_type@2@I_N@Z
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
template void Meshes::_M_insert_overflow(MeshEntry*, const MeshEntry&, const __false_type&, unsigned, bool);
}
