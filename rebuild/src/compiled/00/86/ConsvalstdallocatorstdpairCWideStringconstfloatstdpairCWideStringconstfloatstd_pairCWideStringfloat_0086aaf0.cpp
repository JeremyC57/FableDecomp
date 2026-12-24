// std::_Construct(CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph* p, const CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@VCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@V123@@std@@YIXPAVCMorphSetSkeletalMorph@CMorphSet@CRandomAppearanceMorph@@ABV123@@Z
// Retail: Fable.exe @ 0x0086AAF0, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: FableWin.pdb has std::_Construct of this class in random_appearance_morph.obj (0x028AC320). The next functions, 0x0086AB10 and 0x0086AB50, are __uninitialized_copy and __uninitialized_fill_n of it.
// Copies the name, then the 4 bytes after it. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "engine/CRandomAppearanceMorph.h"
#include "stlport/fable_containers.h"
template void __fastcall std::_Construct(CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph*, const CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph&);
