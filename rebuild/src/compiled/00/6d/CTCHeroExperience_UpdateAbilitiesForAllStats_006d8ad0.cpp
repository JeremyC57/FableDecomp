// CTCHeroExperience::UpdateAbilitiesForAllStats(bool silent) -- re-evaluates the abilities of all ten trainable stats, then the
//   stat-level change hook
// Leaf: ?UpdateAbilitiesForAllStats@CTCHeroExperience@@AAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D8AD0, 46 bytes (+2 int3 padding).
// Names: Ego_r.pdb / FableWin.pdb ?UpdateAbilitiesForAllStats@CTCHeroExperience@@AAEX_N@Z (private).
// Callees: CTCHeroExperience::UpdateAbilitiesForStat(EHeroTrainableStatType, bool) 0x006D8170 and OnStatLevelChange(bool) 0x006D83B0
//   (private, Ego_r.pdb / FableWin.pdb; engine/CTCHeroExperience.h UPGRADESTAT).
// Shape: `xor esi,esi` loop counter over the ten EHeroTrainableStatType values (`cmp esi,0Ah ; jl`), the caller's flag forwarded
//   unchanged (`mov ebx,[esp+8]` hoisted above the loop, `push ebx`), the loop head 16-byte aligned (`jmp` over a `lea ecx,[ecx]`
//   filler) -- a speed-optimised TU. After the loop OnStatLevelChange(false).
// Port (agent DEF34): was a row-local CTCHeroExperience_Methods helper (made-up QAE spellings of the three members); now
//   engine/CTCHeroExperience.h UPGRADESTAT + the add-only FABLE_RETAIL_CTCHEROEXPERIENCE_UPDATEALLSTATS declaration.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_UPGRADESTAT
#define FABLE_RETAIL_CTCHEROEXPERIENCE_UPDATEALLSTATS
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::UpdateAbilitiesForAllStats(bool silent)
{
    for (long stat = 0; stat < 10; ++stat)
        UpdateAbilitiesForStat((EHeroTrainableStatType)stat, silent);
    OnStatLevelChange(false);
}
