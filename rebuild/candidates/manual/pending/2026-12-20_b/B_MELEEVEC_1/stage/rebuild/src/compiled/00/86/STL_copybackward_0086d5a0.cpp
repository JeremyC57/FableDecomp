// std::__copy_backward(first, last, result, const random_access_iterator_tag&, int*) over CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph>.
// Leaf: ??$__copy_backward@PAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@PAV1@H@std@@YIPAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086D5A0, __fastcall, `ret 0Ch`. Backward twin of 0x0086DC10. Callers 0x0086D960, 0x0086E4B0.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> CTextureMorphMap;
template CTextureMorphMap* __fastcall std::__copy_backward(CTextureMorphMap*, CTextureMorphMap*, CTextureMorphMap*, const std::random_access_iterator_tag&, int*);
