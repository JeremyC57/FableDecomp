// NCreatureMode::CModeThunderLightningStorm::Alloc(CThing& thing) -- the mode registry factory: a new CModeThunderLightningStorm for `thing` (operator
//   new(0xc8) 0x00BFEA1A, null-checked, then the constructor 0x00740640), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeThunderLightningStorm@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007428E0, 34 bytes: push esi ; push 0xc8 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeThunderLightningStorm::CModeThunderLightningStorm(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeThunderLightningStorm@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static
//   __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed, the census binder of this spelling).
//   Constructor ??0CModeThunderLightningStorm@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb), the row 0x00740640.
// Naming (PLAN7 Q2, 2026-12-18): port onto the shared engine/NCreatureMode_CModeThunderLightningStorm.h (the 0x0073A210 Alloc form). Was the
//   generated stand-in ?Alloc@CModeThunderLightningStorm@@QAEPAUundefined@@XZ that called a copy constructor ??0CModeThunderLightningStorm@@QAE@ABU0@@Z
//   at 0x00740640 (the incoming register read as `*this`); 0x00740640 is the CThing& constructor.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeThunderLightningStorm.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* FABLE_FASTCALL CModeThunderLightningStorm::Alloc(CThing& thing)
{
    return new CModeThunderLightningStorm(thing);
}
}
