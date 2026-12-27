// CReactionFrequencyTraits::CreateFromType(EReactionFrequencyType) -- makes an object of the class that belongs to the type
// Leaf: ?CreateFromType@CReactionFrequencyTraits@@SIPAV1@W4EReactionFrequencyType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FF930, static, __fastcall. Callee: operator new 0x00BFEA1A.
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The three constructors without arguments are expanded; each stores its class table (0x01264B64, 0x01264B7C, 0x01264B94).
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_CREACTIONFREQUENCYTRAITS_CREATEFROMTYPE
#include "engine/CReactionFrequencyTraits_LinearTime.h"
#include "engine/CReactionFrequencyTraits_PeriodicFrequency.h"
#include "engine/CReactionFrequencyTraits_ControlledCount.h"

CReactionFrequencyTraits* FABLE_FASTCALL CReactionFrequencyTraits::CreateFromType(EReactionFrequencyType type)
{
    switch (type) {
    case REACTION_FREQUENCY_LINEAR_TIME:
        return new CReactionFrequencyTraits_LinearTime;
    case REACTION_FREQUENCY_PERIODIC:
        return new CReactionFrequencyTraits_PeriodicFrequency;
    case REACTION_FREQUENCY_CONTROLLED_COUNT:
        return new CReactionFrequencyTraits_ControlledCount;
    }
    return 0;
}
