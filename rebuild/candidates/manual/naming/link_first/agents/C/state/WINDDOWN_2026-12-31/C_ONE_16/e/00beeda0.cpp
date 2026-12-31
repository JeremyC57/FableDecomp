// std::__pop_heap(first, last, result, value, compare, int*) for the texture-decal entries -- STLport 4.6: the top goes to result, then the heap is mended
// Leaf: ??$__pop_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@H@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@00U10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEEDA0, 147 bytes.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED
#define FABLE_RETAIL_STLP_HEAP
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> THeapEntry;
typedef CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal> TCompare;
extern template std::vector<CCompositeBlendDesc>& std::vector<CCompositeBlendDesc>::operator=(const std::vector<CCompositeBlendDesc>&);   // 0x006CADE0, called
template void FABLE_STLP_FASTCALL std::__pop_heap(THeapEntry*, THeapEntry*, THeapEntry*, THeapEntry, TCompare, int*);
