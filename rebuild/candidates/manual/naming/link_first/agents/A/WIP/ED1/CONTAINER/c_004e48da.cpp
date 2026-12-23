#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CTCContainerRewardHero.h"
class CTCSearchableContainer : public CTCContainerRewardHero {
public:
    CTCSearchableContainer(CThing& thing);
    long NumberOfSearchesRemaining;
};
void* __fastcall CTCSearchableContainer_ScalarDeletingDestructor(void* container, int, unsigned int flags)
{
    static_cast<CTCSearchableContainer*>(container)->CTCSearchableContainer::~CTCSearchableContainer();
    if (flags & 1)
        operator delete(container);
    return container;
}
