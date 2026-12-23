// COpinionDeedEffectsDef::operator=(const COpinionDeedEffectsDef&) -- memberwise copy: deed timing, the effects list, reactions, warning texts and eleven one-bit flags; returns *this
// Leaf: ??4COpinionDeedEffectsDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00471A77, 252 bytes; size TU
// Identity: the 5-byte jump 0x00471A72 to it is COpinionDeedEffectsDef::Copy.
// Callees: CParentDefClassBase::operator= 0x00431ED0, list<COpinionTransientOffset>::operator= 0x00471B73,
//   vector<COpinionDeedReactionDef>::operator= 0x00471CC5, vector<CCharString>::operator= 0x00432EE9.
// Form: engine/COpinionDeedEffectsDef.h.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#include "fable_string.h"
#include "engine/COpinionDeedEffectsDef.h"

COpinionDeedEffectsDef& COpinionDeedEffectsDef::operator=(const COpinionDeedEffectsDef& o) {
    CParentDefClassBase::operator=(o);
    KnowledgeLifeInSeconds=o.KnowledgeLifeInSeconds;
    MinimumSecondsBetweenPostings=o.MinimumSecondsBetweenPostings;
    MinimumSecondsBetweenEffectsForIndividual=o.MinimumSecondsBetweenEffectsForIndividual;
    PreReactionDelayIgnoreOnDelay=o.PreReactionDelayIgnoreOnDelay;
    Effects=o.Effects;
    ReactionPriority=o.ReactionPriority;
    Reaction=o.Reaction;
    ReactionDialogueLayer=o.ReactionDialogueLayer;
    WarningText=o.WarningText;
    CrimeSeverity=o.CrimeSeverity;
    CrimeFineAmount=o.CrimeFineAmount;
    Tutorial=o.Tutorial;
    CanBeHeard=o.CanBeHeard;
    ReactionRestrictToTarget=o.ReactionRestrictToTarget;
    AllowSimultaneousReactionDialogue=o.AllowSimultaneousReactionDialogue;
    CanApologise=o.CanApologise;
    MustNotRunWhenWarned=o.MustNotRunWhenWarned;
    OnlyGetFinedForOneInstance=o.OnlyGetFinedForOneInstance;
    IsFlirting=o.IsFlirting;
    OnReactSetGreeted=o.OnReactSetGreeted;
    AllowSpeechOnNonPureAISpeaker=o.AllowSpeechOnNonPureAISpeaker;
    AllowIndirectReactWhileCarrying=o.AllowIndirectReactWhileCarrying;
    BlockWhileFollowingPlayer=o.BlockWhileFollowingPlayer;
    return *this;
}
