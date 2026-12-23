// std::__copy_backward(std::pair<std::pair<long, long>, CEngineTextureDecal>*, .., const std::random_access_iterator_tag&, int*) -- STLport 4.6 _algobase.h, explicit instantiation of the shared template
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE4E0, length 116 bytes.
// Callees: vector<CCompositeBlendDesc>::operator= @ 0x006CADE0.
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall: first in ecx,
// last in edx, result + the two tag arguments on the stack, `ret 0Ch`): `for (n = last - first; n > 0; --n) *--result = *--last;`
// with the signed count computed once; the moved-back result is returned.
// Element (the manifest label is right): std::pair<std::pair<long,long>, CEngineTextureDecal> = 28 bytes in retail
// (`/ 28`): Ego_r.pdb CEngineTextureDecal = { long OriginalTextureIndex; long DecalID; vector<CCompositeBlendDesc>
// OverlaidBlends } is 24 bytes in the PDB but 20 in retail (STLport vectors are 12 bytes, not the PDB's 16). The
// implicit operator= moves the key pair and the two longs and calls the out-of-line vector operator= @ 0x006CADE0;
// the count lives in the dead `result` argument slot, src/dst and src+0x10/dst+0x10 are the two pointer pairs.
// Leaf: ??$__copy_backward@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@H@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> TextureDecalEntry;
template TextureDecalEntry* __fastcall std::__copy_backward(TextureDecalEntry*, TextureDecalEntry*, TextureDecalEntry*, const std::random_access_iterator_tag&, int*);
