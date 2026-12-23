// std::vector<TElement>::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCActivity@CTCHeroOnlineScoreboard@@V?$allocator@VCActivity@CTCHeroOnlineScoreboard@@@std@@@std@@IAEXPAVCActivity@CTCHeroOnlineScoreboard@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /Gr
// Layout: element stride16 derived from retail pointer division and allocation; concrete identity uncertain except cited caller.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef CTCHeroOnlineScoreboard::CActivity TElement;
template void std::vector<TElement>::_M_insert_overflow(TElement*, const TElement&, const std::__false_type&, unsigned int, bool);