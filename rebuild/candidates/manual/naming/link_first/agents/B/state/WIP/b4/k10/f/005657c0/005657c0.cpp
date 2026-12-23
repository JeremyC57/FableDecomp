// std::__uninitialized_fill_n<TElement*,unsigned int,TElement> for TElement -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCActivity@CTCHeroOnlineScoreboard@@IV12@@std@@YIPAVCActivity@CTCHeroOnlineScoreboard@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005657C0, length 78 bytes, `ret 8`.
// Callers: 0x0056651A, 0x00569072, 0x00569604 (the scoreboard activity vector's fill/insert paths).
// Callees: CCharString copy constructor @ 0x0099EC30 (x3 per element).
// Element: CTCHeroOnlineScoreboard::CActivity (PDB sizeof 0x10; the same model as the landed _Construct 0x00565780):
//   Name +0, Description +4, UnitOfMeasurement +8 (CCharString), NumDecPlacesToShow +0xC, LowerIsBetter +0xD.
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
template TElement* std::__uninitialized_fill_n<TElement*,unsigned int,TElement>(TElement*, unsigned int, const TElement&, const std::__false_type&);