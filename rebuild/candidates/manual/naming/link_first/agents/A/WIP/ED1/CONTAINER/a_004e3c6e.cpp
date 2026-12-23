#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CTCContainerRewardHero.h"
namespace {
void Reference(CTCContainerRewardHero* p) { p->CTCContainerRewardHero::~CTCContainerRewardHero(); }
}
