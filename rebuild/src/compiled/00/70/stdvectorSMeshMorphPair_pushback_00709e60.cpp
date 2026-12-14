// std::vector<SMeshMorphPair>::push_back(const value_type& x) -- STLport append of a (mesh info, texture morph set) pair: copy-construct in place when there is room, else grow through _M_insert_overflow
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00709E60, length 89 bytes. __fastcall (this in ecx), `ret 4`.
// Callees: CArray<CEngineTextureMorph>::CArray(const CArray&) @ 0x005BBDF1 (the morph set's vector copy),
//          vector<pair<CMeshInfo, CEngineTextureMorphSet>>::_M_insert_overflow(pos, x, __false_type, 1, true) @ 0x00709D60.
// Identity: the manifest label "std_vector_Cons_val_CMusicSetEntry" is propagated. 0x00709D60 is the insert-overflow of
//   the vector CTCHeroAttachableAppearanceModifiers::GetMeshesAndMorphSets fills (its inline push_back at 0x00707C49 is
//   this very body); this is the out-of-line COMDAT instance of the same push_back. Element: pair<NGraphicAppearance::
//   CMeshInfo, CEngineTextureMorphSet> (24 bytes retail, see the __uninitialized_copy sibling 0x00709C90).
// Shape: STLport 4.x `push_back(const _Tp& x)`: `if (_M_finish != _M_end_of_storage._M_data) { _Construct(_M_finish, x);
//   ++_M_finish; } else _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true);` -- the pair's explicit memberwise copy
//   constructor (CMeshInfo as three dwords, the morph array through 0x005BBDF1), `add [esi+4],18h`, and the empty
//   __false_type temporary homed in the dead `x` argument slot for the overflow call.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00709e60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?push_back@?$vector@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@V?$allocator@U?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@std@@@2@@std@@QAEXABU?$pair@VCMeshInfo@NGraphicAppearance@@VCEngineTextureMorphSet@@@2@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_STLP_VECTOR_C
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "engine/CEngineTextureMorph.h"
namespace std {
typedef pair<NGraphicAppearance::CMeshInfo, CEngineTextureMorphSet> MeshEntry;
typedef vector<MeshEntry> Meshes;
template<> vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>&);
template<> void Meshes::_M_insert_overflow(MeshEntry*, const MeshEntry&, const __false_type&, unsigned, bool);
template void Meshes::push_back(const MeshEntry&);
}
