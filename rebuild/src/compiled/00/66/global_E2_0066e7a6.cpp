// NHeroInformationScreens::CBase::Copy(const CBase& other) -- empty: the screen base has no state to copy
// Leaf: ?Copy@CBase@NHeroInformationScreens@@QAEXABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066E7A6, 3 bytes: `ret 4`. Its only two references in retail are the calls from
//   CTCInventoryStats::Copy 0x005CDC4B and CTCInventoryAbilities::Copy 0x005F3DF2, each on its +0x130 screen-base subobject.
// Respell (agent DEF45, 2026-12-07): Ego_r.pdb + FableWin.pdb ?Copy@CBase@NHeroInformationScreens@@QAEXABV12@@Z (public non-virtual) on
//   engine/NHeroInformationScreens_CBase.h ORIGINAL_MEMBERS_PASS22; was the shared placeholder ?Hook@T@@QAEXH@Z.
// Size mode: 0x0066E7A6 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#include "engine/NHeroInformationScreens_CBase.h"
namespace NHeroInformationScreens {
void CBase::Copy(const CBase&)
{
}
}
