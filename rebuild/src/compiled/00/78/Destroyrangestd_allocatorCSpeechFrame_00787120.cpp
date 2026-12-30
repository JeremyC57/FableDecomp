// std::_Destroy<CTCSkeletalMorph::CSkeletalMorph*>(first, last) -- STLport 4.6 _construct.h: run the element destructor over the range
// Leaf: ??$_Destroy@PAVCSkeletalMorph@CTCSkeletalMorph@@@std@@YIXPAVCSkeletalMorph@CTCSkeletalMorph@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00787120, 34 bytes, __fastcall, plain `ret`, speed TU.
// Identity: its only caller is vector<CTCSkeletalMorph::CSkeletalMorph>::operator= 0x007871D0 (_Destroy(__copy(...), _M_finish)), which binds this name. The element is
//   Ego_r.pdb's 12-byte CTCSkeletalMorph::CSkeletalMorph (ID, Name, Strength): the loop destroys the CCharString at +4 and steps by 12.
// Was the stand-in _Destroy_range_CSpeechFrame. Its byte twin 0x0047BCA0 is the CHeroLogBook::CQuestObjectiveDesc instance.
// Form: the landed 0x0047BCA0 with the other element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#include "fable_string.h"
#include "engine/CTCSkeletalMorph.h"
template void __fastcall std::_Destroy(CTCSkeletalMorph::CSkeletalMorph*, CTCSkeletalMorph::CSkeletalMorph*);
