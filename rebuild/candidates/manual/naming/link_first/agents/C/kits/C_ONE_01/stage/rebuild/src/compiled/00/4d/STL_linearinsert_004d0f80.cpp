// std::__linear_insert(SFloatStringPair* first, SFloatStringPair* last, SFloatStringPair val, CKeyPairCompareLess comp) -- STLport insertion-sort step over the CSubtitledMessage text map's 8-byte pair<float, CCharString>: a value whose key is below the first element shifts [first, last) up one slot and is assigned to *first, anything else goes through the unguarded insert; the by-value pair is destroyed here
// Leaf: ??$__linear_insert@PAU?$pair@MVCCharString@@@std@@U12@V?$CKeyPairCompareLess@MVCCharString@@@@@std@@YIXPAU?$pair@MVCCharString@@@0@0U10@V?$CKeyPairCompareLess@MVCCharString@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D0F80, 120 bytes (+ int3 padding), `ret 0Ch`.
// Form: as row 0x00A40730 (the same template function), shared headers.
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "engine/CSoundManagerLH.h"
class CCharString;
template void __fastcall std::__linear_insert<std::pair<float, CCharString> *, std::pair<float, CCharString>, CKeyPairCompareLess<float, CCharString> >(std::pair<float, CCharString> *, std::pair<float, CCharString> *, std::pair<float, CCharString>, CKeyPairCompareLess<float, CCharString>);
