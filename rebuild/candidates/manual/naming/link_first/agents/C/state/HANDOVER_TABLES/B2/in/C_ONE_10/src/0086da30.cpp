// std::__introsort_loop over the texture morphs of a CVectorMap
// Leaf: ??$__introsort_loop@PAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@U12@HV?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@00HV?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@Z
// Layout: 12byte value, unsigned key+0 and8byte trivially copied payload+4;4byte comparator; actual payload aliases unknown.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086DA30.
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> TElem;
typedef CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> TLess;
template void __fastcall std::__introsort_loop(TElem*, TElem*, TElem*, int, TLess);
