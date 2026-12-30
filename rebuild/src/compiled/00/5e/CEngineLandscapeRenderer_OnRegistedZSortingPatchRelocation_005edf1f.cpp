// CEngineLandscapeRenderer::OnRegistedZSortingPatchRelocation
// Leaf: ?SetExperienceSpentOnAbility@CTCInventoryAbilities@@QAEXW4EHeroAbility@@J@Z
// 0x005edf1f
// mov eax,[ecx+0x148]; mov ecx,[esp+8]; mov edx,[esp+4]; mov [eax+edx*4],ecx; ret 8
//
// __fastcall (this=ecx), two stack args: (index, value).
// this->m_zSortingPatchArray[index] = value;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SETEXPERIENCESPENTONABILITY_ONE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryAbilities.h"
void CTCInventoryAbilities::SetExperienceSpentOnAbility(EHeroAbility ability, long amount)
{
    ExperienceSpentOnAbilities[ability] = amount;
}
