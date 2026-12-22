// Leaf: ??$sort_heap@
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
