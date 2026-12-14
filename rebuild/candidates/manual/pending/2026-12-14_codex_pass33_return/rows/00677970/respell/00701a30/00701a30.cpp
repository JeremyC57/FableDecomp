// Flags: /O2 /Oy /W3
// Leaf: ?GetType@CReactionFrequencyTraits_PeriodicFrequency@@UBE?AW4EReactionFrequencyType@@XZ
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"

EReactionFrequencyType CReactionFrequencyTraits_PeriodicFrequency::GetType() const
{
    return REACTION_FREQUENCY_PERIODIC;
}
