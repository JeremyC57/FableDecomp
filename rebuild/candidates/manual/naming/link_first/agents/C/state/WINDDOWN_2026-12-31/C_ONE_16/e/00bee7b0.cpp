// std::__copy(first, last, result, random_access_iterator_tag, int*) for pair<pair<long, long>, CEngineTextureDecal> -- STLport 4.6: assign the elements in order
// Leaf: ??$__copy@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@H@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE7B0, 133 bytes.
// Callee: vector<CCompositeBlendDesc>::operator= 0x006CADE0.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> TDecalPair;
template TDecalPair* __fastcall std::__copy(TDecalPair*, TDecalPair*, TDecalPair*, const std::random_access_iterator_tag&, int*);
