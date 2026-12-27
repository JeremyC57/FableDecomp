// CHeroMarriageDef::Transfer(CPersistContext& context) -- persist WeddingTimeForScreenToFadeOut, WeddingTimeForScreenToFadeIn, WeddingAfterFrescoTimeOfDayFastForwardTo, SecondsJustMarriedDuration, HeroStatRenownIncreasePerMarriage, SecondsBetweenCheckingPlayersAppearance, SecondsMaxTimeWithinNoticingCanReact, FatnessChangeThresholdForComment, SecondsBetweenReceivingGiftOpinionReactionCanHappen, SecondsThatGiftsReceivedWillBeRemembered, FramesBetweenCullingOldGifts, SecondsBetweenEvaluatingGiftOpinion, SecondsBetweenGiftGivingOpportunities, ChanceThatGiftWillBeGiven, AmountOfGoldPerHourOfMarriageToIncreaseGiftGivingPriceValuePerHourOfPlay, MaxNumHoursOfMarriageToIncreaseGiftGivingPriceValue, MultiplierForGiftGivingValueEveryOpportunity, MaxDistanceFromMaxStatsThatGiftsCanBeGiven, SecondsBetweenEvaluatingLoveAttitude, SecondsOutOfTheRegionForLoveAttitudeToDecayOneToZero, ThresholdForLoveAttitudeOverride, FallenInLoveSoundCriteria, FallenInLoveSoundGain, FianceeOpinionPersonalityDef, ProbabilityOfCourtingAdviceOnGreet, SecondsTimeSinceSeeingYouMinThreshold, SecondsRunOutWifeOnViolenceHateSpike, PeakEffectWifeOnViolenceHateSpike, PersistEffectWifeOnViolenceHateSpike, SecsInHateBeforeDivorceOccurs, SecsInHateBetweenDivorceWarnings, TextGuiWifeDivorceOccurred, TextGuiWifeDivorceRenting, HeroStatMoralityInOpinionFormChangePerDivorce, SecsInLoveAndHusbandPresentBeforeSexOffered, SecsInLoveAndHusbandPresentBetweenSexOffers, TextGuiWifeSexOffered, SecsMinSoundDurationInSexCutscene, SecsWaitAfterSoundInSexCutscene and DialogueGroupForSexCutscene
// Leaf: ?Transfer@CHeroMarriageDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00452398.
// Name: slot 18 of the class table 0x01232074; Ego_r.pdb 0x00456BAF, FableWin.pdb 0x0193D046.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CHEROMARRIAGEDEF_ALLOC
#define FABLE_RETAIL_CHEROMARRIAGEDEF_RTTI_DECLS
#define FABLE_RETAIL_CHEROMARRIAGEDEF_COPY_DECLS
#define FABLE_RETAIL_CHEROMARRIAGEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CHeroMarriageDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CHeroMarriageDef::Transfer(CPersistContext& context)
{
    context.Transfer(WeddingTimeForScreenToFadeOut);
    context.Transfer(WeddingTimeForScreenToFadeIn);
    context.Transfer(WeddingAfterFrescoTimeOfDayFastForwardTo);
    context.Transfer(SecondsJustMarriedDuration);
    context.Transfer(HeroStatRenownIncreasePerMarriage);
    context.Transfer(SecondsBetweenCheckingPlayersAppearance);
    context.Transfer(SecondsMaxTimeWithinNoticingCanReact);
    context.Transfer(FatnessChangeThresholdForComment);
    context.Transfer(SecondsBetweenReceivingGiftOpinionReactionCanHappen);
    context.Transfer(SecondsThatGiftsReceivedWillBeRemembered);
    context.Transfer(FramesBetweenCullingOldGifts);
    context.Transfer(SecondsBetweenEvaluatingGiftOpinion);
    context.Transfer(SecondsBetweenGiftGivingOpportunities);
    context.Transfer(ChanceThatGiftWillBeGiven);
    context.Transfer(AmountOfGoldPerHourOfMarriageToIncreaseGiftGivingPriceValuePerHourOfPlay);
    context.Transfer(MaxNumHoursOfMarriageToIncreaseGiftGivingPriceValue);
    context.Transfer(MultiplierForGiftGivingValueEveryOpportunity);
    context.Transfer(MaxDistanceFromMaxStatsThatGiftsCanBeGiven);
    context.Transfer(SecondsBetweenEvaluatingLoveAttitude);
    context.Transfer(SecondsOutOfTheRegionForLoveAttitudeToDecayOneToZero);
    context.Transfer(ThresholdForLoveAttitudeOverride);
    context.Transfer(FallenInLoveSoundCriteria);
    context.Transfer(FallenInLoveSoundGain);
    context.Transfer(FianceeOpinionPersonalityDef);
    context.Transfer(ProbabilityOfCourtingAdviceOnGreet);
    context.Transfer(SecondsTimeSinceSeeingYouMinThreshold);
    context.Transfer(SecondsRunOutWifeOnViolenceHateSpike);
    context.Transfer(PeakEffectWifeOnViolenceHateSpike);
    context.Transfer(PersistEffectWifeOnViolenceHateSpike);
    context.Transfer(SecsInHateBeforeDivorceOccurs);
    context.Transfer(SecsInHateBetweenDivorceWarnings);
    context.Transfer(TextGuiWifeDivorceOccurred);
    context.Transfer(TextGuiWifeDivorceRenting);
    context.Transfer(HeroStatMoralityInOpinionFormChangePerDivorce);
    context.Transfer(SecsInLoveAndHusbandPresentBeforeSexOffered);
    context.Transfer(SecsInLoveAndHusbandPresentBetweenSexOffers);
    context.Transfer(TextGuiWifeSexOffered);
    context.Transfer(SecsMinSoundDurationInSexCutscene);
    context.Transfer(SecsWaitAfterSoundInSexCutscene);
    context.Transfer(DialogueGroupForSexCutscene);
}
