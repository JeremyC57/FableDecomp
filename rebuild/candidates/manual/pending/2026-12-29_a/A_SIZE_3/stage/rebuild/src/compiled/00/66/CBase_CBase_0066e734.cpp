// NHeroInformationScreens::CBase::CBase() -- information-screen base constructor: only the vtable store
// Leaf: ??0CBase@NHeroInformationScreens@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066E734, 9 bytes: `mov eax,ecx ; mov dword ptr [eax],0x0123A3E0 ; ret`.
// Identity: Ego_r.pdb + FableWin.pdb ??0CBase@NHeroInformationScreens@@QAE@XZ (both name sets hold the constructor); reloc_bindings
//   already binds that spelling here (witness 0x005CD2A6, the CTCInventoryStats constructor's second-base call). The vftable it stores
//   is NHeroInformationScreens::CBase's 0x0123A3E0 (bound ??_7CBase@NHeroInformationScreens@@6B@, witness 0x005B7049; Ego_d PUB32):
//   slots 0..2 _purecall 0x00BFEA08 (retail: GetScreenName / GetPlayerMode / GetScreenType are pure), slot 3
//   IsInventoryScreen 0x004D2E41.
// Port (agent DEF36, NAME_FIXES DEF35): was a row-local `struct CBase { virtual void v00(); CBase(); }` at global scope (self
//   ??0CBase@@QAE@XZ); a namespace move is more than a name / access / qualifier respell (R522-7), so the row now takes the shared
//   engine/NHeroInformationScreens_CBase.h with its existing FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22 class
//   (Ego_r.pdb members: CBase(), ~CBase(), Copy, the three pure virtuals, IsInventoryScreen). No header change.
// Size mode: 0x0066E734 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#include "engine/NHeroInformationScreens_CBase.h"

NHeroInformationScreens::CBase::CBase()
{
}
