// std::sort_heap(pair<pair<long, long>, CEngineTextureDecal>* first, last, CKeyPairCompareLess comp) -- STLport sort_heap over the decal table: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF350, length 231 bytes (+ int3 padding), `__fastcall`, `ret 4`. Caller: 0x00BEF700.
// Callees: __pop_heap @ 0x00BEEDA0 (out of line), malloc @ 0x00BFEA0E, __uninitialized_copy of the blend descriptors @ 0x005BAF28.
// Layout: CEngineTextureDecal (Ego_r.pdb): OriginalTextureIndex, DecalID, vector<CCompositeBlendDesc> OverlaidBlends; with the key pair 28 bytes.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26
#define FABLE_RETAIL_STLP_SORT_HEAP_POP_HEAP_DECL
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> TextureDecalEntry;
template void __fastcall std::sort_heap(TextureDecalEntry*, TextureDecalEntry*, CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal>);
