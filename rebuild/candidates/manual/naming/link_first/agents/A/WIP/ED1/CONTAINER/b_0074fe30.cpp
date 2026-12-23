#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CTCContainerRewardHero.h"
void* __fastcall CTCContainerRewardHero_scalar_deleting_destructor(CTCContainerRewardHero* hero, int edx_unused, unsigned int flags)
{
    hero->CTCContainerRewardHero::~CTCContainerRewardHero();
    if (flags & 1)
        operator delete(hero);
    return hero;
}
