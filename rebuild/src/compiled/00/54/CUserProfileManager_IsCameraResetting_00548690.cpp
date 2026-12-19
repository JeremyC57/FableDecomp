// CUserProfileManager::IsCameraResetting() const -- the camera-resetting option, from the new profile values when they are in use
// Leaf: ?IsCameraResetting@CUserProfileManager@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00548690, oracle length 18 bytes.
// Retail bytes:  mov al,[ecx+0Ch] ; test al,al ; je O ; mov al,[ecx+12Ch] ; ret ; O: mov al,[ecx+79h] ; ret
// engine/CUserProfileManager.h (FABLE_RETAIL_PCMOUSELOOK_PASS24 branch): UseNewProfileValues +0x0C, CameraResetting +0x79,
//   CameraResettingNewProfile +0x12C.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x005C2140 + FableWin.pdb 0x02276380 ?IsCameraResetting@CUserProfileManager@@QBE_NXZ, the
//   spelling the retail callers bind at 0x00548690 (call sites 0x00548972, 0x00548CF0); was a made-up free `__fastcall` function on a char view.
// Form: the in-class body of engine/CUserProfileManager.h (the branch the landed caller 0x00873E10 includes), emitted here as a pick-any
//   COMDAT by the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", the r16 / 0x008C3510
//   form). 0x00873E10 emits the same copy (comdat_cmp IDENTICAL).
#define FABLE_RETAIL_PCMOUSELOOK_PASS24
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CUserProfileManager.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CUserProfileManager::*IsCameraResettingPtr)() const;
IsCameraResettingPtr AddressOfIsCameraResetting() { return &CUserProfileManager::IsCameraResetting; }
}
