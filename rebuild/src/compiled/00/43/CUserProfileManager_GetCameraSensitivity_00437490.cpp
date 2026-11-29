// CUserProfileManager::GetHUDAlpha() const -- the HUD alpha of the profile in use (the new-profile value while UseNewProfileValues is set)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00437490, oracle length 18 bytes, plain `ret` (speed TU).
// Leaf: ?GetHUDAlpha@CUserProfileManager@@QBEMXZ
// Name (NF493 / NF492, PROVEN): Ego_r.pdb + FableWin.pdb ?GetHUDAlpha@CUserProfileManager@@QBEMXZ (HUDAlpha +0x20 / HUDAlphaNewProfile +0xE0;
//   Ego_r order GetGamma, GetHUDAlpha = 0x00437470, 0x00437490; the slider binder 0x0054BBB0 already binds it here). Was the stand-in
//   ?Get@T@@QAEMXZ.
// Model (header port HP3, 2026-11-29): the shared header's FABLE_RETAIL_CUSERPROFILEMANAGER_GAMMA body (whose includer 0x00439070 emits
//   a pick-any copy EQ here), emitted pick-any like that copy (GOTCHAS nf86 / nf88).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GAMMA
#include "engine/CUserProfileManager.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CUserProfileManager::GetHUDAlpha so this object emits it out of line
// as a pick-any COMDAT (retail 0x00437490 is that out-of-line copy). Internal to this TU; never called.
float (CUserProfileManager::* ReferenceGetHUDAlpha())() const
{
    return &CUserProfileManager::GetHUDAlpha;
}
}
