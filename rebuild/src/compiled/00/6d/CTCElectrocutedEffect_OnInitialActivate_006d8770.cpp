// CTCHeroExperience::ResetExperiencePickUpMultiplier() -- zero the pick-up multiplier parameter, recompute the combo multiplier
// (not an increase) and run the multiplier-decrease update
// Leaf: ?ResetExperiencePickUpMultiplier@CTCHeroExperience@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D8770, 25 bytes: `push esi ; mov esi,ecx ; push 0 ; mov [esi+30h],0 ; call 0x006D7F20 ;
//   mov ecx,esi ; pop esi ; jmp 0x006D7E70`.
// Identity (NF569): Ego_r.pdb 0x0058A460 / FableWin.pdb 0x01EF18F0 ?ResetExperiencePickUpMultiplier@CTCHeroExperience@@QAEXXZ (FableWin debug
//   body 37 bytes, tc_hero_experience.obj); the landed 0x007EC710 (CTCActionUseBed::GlobalUpdate) already binds that spelling to 0x006D8770.
//   The callees are the private ?UpdateComboMultiplier@CTCHeroExperience@@AAEX_N@Z (0x006D7F20, reads ExperienceMultiplierParam +0x30) and
//   ?OnComboMultiplierDecrease@CTCHeroExperience@@AAEXXZ (0x006D7E70), both Ego_r + FableWin. Was the free stand-in
//   ?CTCElectrocutedEffect_OnInitialActivate@@YIXPAVCTCElectrocutedEffect@@@Z calling ?helper_6d7f20@@YGXH@Z / ?base_6d7e70@@YIXPAVCTCElectrocutedEffect@@@Z.
// HP38 port (F569-1). Layout: engine/CTCHeroExperience.h retail branch (ExperienceMultiplierParam +0x30, retail STLport vectors).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MULTISTRIKE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_COMBODECREASE
#define FABLE_RETAIL_BED_GLOBAL_UPDATE_PASS29
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

void CTCHeroExperience::ResetExperiencePickUpMultiplier()
{
    ExperienceMultiplierParam = 0.0f;
    UpdateComboMultiplier(false);
    OnComboMultiplierDecrease();
}
