// std::vector<CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@VCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@V?$allocator@VCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@@std@@@std@@QAEXABVCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086d7d0, 72 bytes, thiscall, `ret 4`.
// Identity (probable): its growth callee 0x0086D370 is bound ?_M_insert_overflow@?$vector@VCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@@std@@... (its other caller CreateRandomMorphEntry 0x0086B9B2 builds CMorphSet entries); 8-byte element {CCharString Name; float Strength} = Ego_r.pdb CMorphSetSkeletalMorph; no caller (unreferenced).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30, vector::_M_insert_overflow 0x0086D370.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CRandomAppearanceMorph.h"
#include "stlport/fable_containers.h"
template void std::vector<CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph >::push_back(const CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph&);
