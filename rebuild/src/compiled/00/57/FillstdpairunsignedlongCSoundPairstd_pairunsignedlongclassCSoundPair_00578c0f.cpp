// Leaf: ??$fill@PAUExperienceSpendInfo@CTCInventoryExperience@@U12@@std@@YIXPAUExperienceSpendInfo@CTCInventoryExperience@@0ABU12@@Z
// void __fastcall std::fill<struct CTCInventoryExperience::ExperienceSpendInfo *, struct CTCInventoryExperience::ExperienceSpendInfo>(struct CTCInventoryExperience::ExperienceSpendInfo *, struct CTCInventoryExperience::ExperienceSpendInfo *, struct CTCInventoryExperience::ExperienceSpendInfo const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00578C0F.
#pragma optimize("s",on)
// std::_Fill<pair<unsigned long, CSoundPair>*, pair<...> > @ 0x00578c0f
// Fills [_First, _Last) with _Val. _Ty is a 12-byte POD.

#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#include "engine/CTCInventoryExperience.h"
template void __fastcall std::fill(CTCInventoryExperience::ExperienceSpendInfo*, CTCInventoryExperience::ExperienceSpendInfo*, const CTCInventoryExperience::ExperienceSpendInfo&);
