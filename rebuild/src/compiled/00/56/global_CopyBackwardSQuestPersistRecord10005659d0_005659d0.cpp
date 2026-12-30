// std::__copy_backward<CTCHeroOnlineScoreboard::CActivity*, CTCHeroOnlineScoreboard::CActivity*, int>(first, last, result, const random_access_iterator_tag&, int*) -- STLport 4.6: assign the range backwards
// Leaf: ??$__copy_backward@PAVCActivity@CTCHeroOnlineScoreboard@@PAV12@H@std@@YIPAVCActivity@CTCHeroOnlineScoreboard@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005659D0, 91 bytes, __fastcall, `ret 0Ch`. Caller: vector<CActivity>::_M_fill_insert 0x00569550 (landed).
// Element: 16 bytes, three CCharStrings (operator= 0x0099EFB0, three calls an element) and two bools.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type, as in 0x00569550.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef CTCHeroOnlineScoreboard::CActivity TElement;
template TElement* __fastcall std::__copy_backward<TElement*, TElement*, int>(TElement*, TElement*, TElement*, const std::random_access_iterator_tag&, int*);
