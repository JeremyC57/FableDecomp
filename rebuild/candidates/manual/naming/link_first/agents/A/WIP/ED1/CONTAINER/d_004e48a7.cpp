#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CTCContainerRewardHero.h"
class CTCSearchableContainer : public CTCContainerRewardHero {
public:
    CTCSearchableContainer(CThing& thing);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    long NumberOfSearchesRemaining;                    // +0x1c
};
CTCSearchableContainer::CTCSearchableContainer(CThing& thing)
    : CTCContainerRewardHero(thing), NumberOfSearchesRemaining(0)
{
}
