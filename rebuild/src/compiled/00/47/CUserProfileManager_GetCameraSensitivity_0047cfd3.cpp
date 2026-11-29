// CUserProfileManager::GetDialogueVolume() const -- the dialogue volume of the profile in use (the new-profile value while
// UseNewProfileValues is set)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0047CFD3, oracle length 17 bytes, plain `ret` (size TU: this COMDAT and 0x0047CFC2
//   sit contiguous at odd addresses).
// Leaf: ?GetDialogueVolume@CUserProfileManager@@QBEMXZ
// Name (NF493 / NF492, PROVEN): Ego_r.pdb + FableWin.pdb ?GetDialogueVolume@CUserProfileManager@@QBEMXZ (DialogueVolume +0x2C /
//   DialogueVolumeNewProfile +0xEC; the slider binder 0x0054BBB0 already binds it here). Was the stand-in free fastcall
//   ?GetCameraSensitivity@CUserProfileManager@@QAEMXZ.
// Model (header port HP3, 2026-11-29): the shared header's FABLE_RETAIL_CUSERPROFILEMANAGER_VOLUME body, emitted as a pick-any COMDAT
//   like every includer's copy (GOTCHAS nf86 / nf88). Under this TU's size mode the body gives the retail 17-byte form; /O2 includers
//   emit an 18-byte copy of the same body, which retail's linker also discarded (HP3 NOTES, item 1).
#pragma optimize("s",on)
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VOLUME
#include "engine/CUserProfileManager.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CUserProfileManager::GetDialogueVolume so this object emits it out
// of line as a pick-any COMDAT (retail 0x0047CFD3 is that out-of-line copy). Internal to this TU; never called.
float (CUserProfileManager::* ReferenceGetDialogueVolume())() const
{
    return &CUserProfileManager::GetDialogueVolume;
}
}
