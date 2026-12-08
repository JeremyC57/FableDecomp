// NCreatureMode::CModeJackOfBladesFlash::Alloc(CThing& thing) -- the mode registry factory: a new CModeJackOfBladesFlash for `thing` (operator new(0x98)
//   0x00BFEA1A, null-checked, then the constructor 0x008D7E60), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeJackOfBladesFlash@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073A2E0, 34 bytes: push esi ; push 0x98 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeJackOfBladesFlash::CModeJackOfBladesFlash(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb 0x00750F90 + FableWin.pdb 0x024BAF90 ?Alloc@CModeJackOfBladesFlash@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
//   (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed, binding line).
//   Constructor ??0CModeJackOfBladesFlash@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r 0x008191C0 + FableWin 0x02849430; user-declared public), the row
//   0x008D7E60 as respelt by run uJF (agent BEH65).
// Model (the nM4 / 0x007426F0 Alloc form): the shared engine/NCreatureMode_CModeJackOfBladesFlash.h (Ego_r layout, sizeof 0x98 = the allocation) through
//   its add-only opt-in FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT (Alloc and the ctor declared), on the typed CModeBase / CModeStandBase view. No cast:
//   CModeBase is at offset 0.
// Unit (agent BEH65): lands with or after run uJF, which respells the ctor 0x008D7E60 (until then the old CThing* spelling is defined).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeJackOfBladesFlash.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* FABLE_FASTCALL CModeJackOfBladesFlash::Alloc(CThing& thing)
{
    return new CModeJackOfBladesFlash(thing);
}
}