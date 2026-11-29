// CUserProfileManager::GetCameraSensitivity() const -- the camera sensitivity of the profile in use (the new-profile value while
// UseNewProfileValues is set)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054A510, oracle length 18 bytes, plain `ret` (speed TU).
// Leaf: ?GetCameraSensitivity@CUserProfileManager@@QBEMXZ
// Name (NF493 / NF492, PROVEN): Ego_r.pdb + FableWin.pdb ?GetCameraSensitivity@CUserProfileManager@@QBEMXZ (CameraSensitivity +0x7C /
//   CameraSensitivityNewProfile +0x130; the slider binder 0x0054BBB0 already binds it here). Was the stand-in free fastcall
//   ?GetCameraSensitivity@@YIMPAVCUserProfileManager@@@Z.
// Model (header port HP3, 2026-11-29): the shared header's FABLE_RETAIL_CUSERPROFILEMANAGER_CYLINDER_INPUT body (the block whose
//   includer 0x0085C470 emits a pick-any copy EQ here), emitted pick-any like that copy (GOTCHAS nf86 / nf88).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_CYLINDER_INPUT
#include "engine/CUserProfileManager.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CUserProfileManager::GetCameraSensitivity so this object emits it
// out of line as a pick-any COMDAT (retail 0x0054A510 is that out-of-line copy). Internal to this TU; never called.
float (CUserProfileManager::* ReferenceGetCameraSensitivity())() const
{
    return &CUserProfileManager::GetCameraSensitivity;
}
}
