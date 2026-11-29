// CUserProfileManager::GetMusicVolume() const -- the music volume of the profile in use (the new-profile value while
// UseNewProfileValues is set)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054A4F0, oracle length 18 bytes, plain `ret` (speed TU).
// Leaf: ?GetMusicVolume@CUserProfileManager@@QBEMXZ
// Name (NF493 / NF492, PROVEN): Ego_r.pdb + FableWin.pdb ?GetMusicVolume@CUserProfileManager@@QBEMXZ (MusicVolume +0x28 /
//   MusicVolumeNewProfile +0xE8; the slider binder 0x0054BBB0 already binds it here). Was the stand-in ?fn_0054a4f0@@YIMPAD@Z.
// Model (header port HP3, 2026-11-29): fable_user_profile.h's retail class (FABLE_RETAIL_CUSERPROFILEMANAGER), whose inline
//   GetMusicVolume cites this COMDAT, emitted pick-any (GOTCHAS nf86 / nf88). No header edit.
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#include "fable_user_profile.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CUserProfileManager::GetMusicVolume so this object emits it out
// of line as a pick-any COMDAT (retail 0x0054A4F0 is that out-of-line copy). Internal to this TU; never called.
float (CUserProfileManager::* ReferenceGetMusicVolume())() const
{
    return &CUserProfileManager::GetMusicVolume;
}
}
