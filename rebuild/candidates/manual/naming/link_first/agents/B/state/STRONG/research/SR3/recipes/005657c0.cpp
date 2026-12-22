// Leaf: ??$__uninitialized_fill_n@
// Flags: /Gr
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/CTCHeroOnlineScoreboard.h"
typedef CTCHeroOnlineScoreboard::CActivity TElement;
template TElement* std::__uninitialized_fill_n<TElement*,unsigned int,TElement>(TElement*, unsigned int, const TElement&, const std::__false_type&);
