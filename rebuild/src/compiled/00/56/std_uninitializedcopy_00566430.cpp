// std::__uninitialized_copy for CTCHeroOnlineScoreboard::CActivity -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCActivity@CTCHeroOnlineScoreboard@@PAV12@@std@@YIPAVCActivity@CTCHeroOnlineScoreboard@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00566430, length 82 bytes, `ret 8`.
// Element: 16 bytes = three CCharStrings (+0, +4, +8) and two byte flags (+0xC, +0xD); implicit copy constructor
// (three out-of-line string copies, then the two bytes). No PDB record of this shape; the owner is not established
// (callers: the landed vector fill-insert 0x00568FC0 and resize 0x00569550, manifest "vector_QuestPair_"):
// descriptive names.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef CTCHeroOnlineScoreboard::CActivity TElement;
template TElement* std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);
