// Leaf: ??$sort@PAVCCharString@@@std@@YIXPAVCCharString@@0@Z
// Flags: /Gr
// STLport two-argument sort over the retail raw-pointer CCharString vector.
#define FABLE_RETAIL_STLP_SORT_INLINE
#define FABLE_RETAIL_STLP_SORT2_CHARSTRING_PASS32
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::sort(CCharString*,CCharString*);
