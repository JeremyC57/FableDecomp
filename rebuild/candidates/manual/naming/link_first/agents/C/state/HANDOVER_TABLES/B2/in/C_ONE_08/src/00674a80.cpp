// std::_Construct over the map of texture morphs -- copy-constructs it in place
// Leaf: ??$_Construct@V?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@V1@@std@@YIXPAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00674A80.
#include <new>
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> TElem;
template void __fastcall std::_Construct(TElem*, const TElem&);
