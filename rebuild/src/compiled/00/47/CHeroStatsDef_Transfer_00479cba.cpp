// CHeroStatsDef::Transfer(CPersistContext& context) -- reads or writes every member
// Leaf: ?Transfer@CHeroStatsDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479CBA, 570 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 18 of the class table 0x012339DC.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSTATSDEF_VECTORS
#define FABLE_RETAIL_CHEROSTATSDEF_DEF_OVERRIDES
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierScalingDef.h"
#include "engine/CAbilityTrackDef.h"
#include "engine/CPersistContext.h"
#include "engine/CHeroStatsDef.h"

void CHeroStatsDef::Transfer(CPersistContext& context)
{
    context.Transfer(MaximumStamina);
    context.Transfer(NumberOfSecondsAfterUseStaminaStartsRefilling);
    context.Transfer(NumberOfSecondsAfterChangeHealthStartsRefilling);
    context.Transfer(NumberOfSecondsBetweenHealthRefills);
    context.Transfer(StaminaToRegainPerSecond);
    context.Transfer(HealthToRegainPerRefill);
    context.Transfer(RenownLossOnDeath);
    context.Transfer(MoneyLossOnDeath);
    context.Transfer(MaximumMoney);
    context.Transfer(MaximumExpToSpend);
    context.Transfer(ExpToSpendAtWhichToDisplayTutorial);
    context.Transfer(MinAge);
    context.Transfer(MaxAge);
    context.TransferVectorOfSubComponents(AppearanceModifierScaling);
    context.Transfer(AmountFatnessIncreasesPerPointOfOverEating);
    context.Transfer(NumberOfMinutesBetweenFatnessReductions);
    context.Transfer(AmountFatnessDecreasesPerReduction);
    context.Transfer(DrinkAffectMultiplierMultiplier);
    context.Transfer(MinVomitTime);
    context.Transfer(MaxVomitTime);
    context.Transfer(MinTimeBeforeVomiting);
    context.Transfer(MaxTimeBeforeVomiting);
    context.Transfer(PintsOfSobrietyPerSecondOfPuke);
    context.Transfer(PintsToDrunk);
    context.Transfer(PintsToVomit);
    context.Transfer(AlcoholAbsorbtionPerSecond);
    context.TransferVector(RenownLevelCosts);
    context.TransferVector(RenownLevelMaxFollowers);
    context.TransferVector(RenownLevelMaxBoastingCrowd);
    context.Transfer(MaxMorality);
    context.Transfer(MaxMoralityAsChild);
    context.Transfer(MaxExtraMaxHitPoints);
    context.Transfer(MaxExtraMaxStaminaPoints);
    context.Transfer(MoralityChangeOnTheftFromHome);
    context.Transfer(MoralityChangeOnTheftFromShop);
    context.Transfer(MoralityChangeOnVandalism);
    context.Transfer(MoralityChangeOnPicklock);
    context.TransferVector(TradeSkillForGuileLevel);
    context.TransferVectorOfSubComponents(StatLevels);
    context.TransferVector(MaxHitPointsPerHealthLevel);
    context.TransferVector(MaxStaminaPointsPerMagicPowerLevel);
    context.TransferVector(SoundDistanceMultiplierPerStealthLevel);
    context.TransferVector(VisibilityMultiplierPerStealthLevel);
}
