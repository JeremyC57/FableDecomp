// CUserProfileManager::GetShowTargetingStatus() const -- the show-targeting-status option, from the new profile values when they are in use
// Leaf: ?GetShowTargetingStatus@CUserProfileManager@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00548740, oracle length 18 bytes.
// Retail bytes:  mov al,[ecx+0Ch] ; test al,al ; je C ; mov al,[ecx+134h] ; ret ; C: mov al,[ecx+6Ch] ; ret
// engine/CUserProfileManager.h (FABLE_RETAIL_CUSERPROFILEMANAGER_ORIGINAL_TARGETING_QUERY + _TARGETINGSTATUS): UseNewProfileValues
//   +0x0C, ShowTargetingStatus +0x6C, ShowTargetingStatusNewProfile +0x134.
// Name (LF6 link-first, 2026-12-20): ?GetShowTargetingStatus@CUserProfileManager@@QBE_NXZ (FableWin.pdb, one PDB set), the spelling the retail caller
//   0x0064BFBA binds at 0x00548740; was the made-up CUserProfileManager_Retail::IsShowingTargetingStatus on a local view.
// Form (owner rule 3, RULE 3 CONFIRMED, form (a)): the in-class body of engine/CUserProfileManager.h, emitted here as a pick-any COMDAT by the
//   address-taking scaffolding helper (the r16 / 0x008C3510 form, as the sibling 0x00548690). 0x0064BFBA emits the same copy (comdat_cmp IDENTICAL).
#define FABLE_RETAIL_CUSERPROFILEMANAGER_ORIGINAL_TARGETING_QUERY
#define FABLE_RETAIL_CUSERPROFILEMANAGER_TARGETINGSTATUS
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CUserProfileManager.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its caller's copy; never called; r16's form)
typedef bool (CUserProfileManager::*GetShowTargetingStatusPtr)() const;
GetShowTargetingStatusPtr AddressOfGetShowTargetingStatus() { return &CUserProfileManager::GetShowTargetingStatus; }
}
