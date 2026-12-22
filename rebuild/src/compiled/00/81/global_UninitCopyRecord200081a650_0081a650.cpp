// std::__uninitialized_copy(first, last, result, const __false_type&) over CTextureMorphEntry -- copy-construct [first, last) into raw storage
// Leaf: ??$__uninitialized_copy@PAVCTextureMorphEntry@@PAV1@@std@@YIPAVCTextureMorphEntry@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081A650, 68 bytes, `ret 8`, /Gr __fastcall.
// Identity: the landed vector<CTextureMorphEntry>::_M_fill_insert 0x0081D0B0 calls it with this spelling; CTextureMorphEntry is 20 bytes in Ego_r.pdb.
// Callees: none.
// Body: the STLport 4.6 text of the shared model stlport/fable_containers.h, explicitly instantiated; same bytes as the earlier local model.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ?UninitCopy_Record20_0081a650@@YIPAUSRecord20@@PBU1@0PAU1@ABU__false_type@@@Z.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
enum EHeroMorphType { HERO_MORPH_TYPE_NONE };
enum ECompositeBlendType { COMPOSITE_BLEND_NONE };

class CTextureMorphEntry {                           // Ego_r.pdb, 20 bytes, trivially copyable (the model of the landed 0x0081D0B0)
public:
    EHeroMorphType      MorphType;                   // +0x00
    long                TextureLayer;                // +0x04
    long                ReplacingTextureIndex;       // +0x08
    long                BankIndex;                   // +0x0c
    ECompositeBlendType Blend;                       // +0x10
};
template CTextureMorphEntry* __fastcall std::__uninitialized_copy<CTextureMorphEntry*, CTextureMorphEntry*>(CTextureMorphEntry*, CTextureMorphEntry*, CTextureMorphEntry*, const std::__false_type&);
