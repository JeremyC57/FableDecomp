// NCreatureMode::CModeDragonFlying::Alloc(CThing& thing) -- the creature-mode factory: a new CModeDragonFlying(thing) (operator new(0x94) 0x00BFEA1A,
//   null-checked, the out-of-line constructor 0x007437C0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeDragonFlying@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743CC0, 34 bytes, static __fastcall (the thing in ecx).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeDragonFlying@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (bound). Ctor
//   ??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; the landed row's self after run rM4). The shared header
//   engine/NCreatureMode_CModeDragonFlying.h already declares Alloc, the ctor and GetType (sizeof 0x94 asserted = the operator new size).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS   // the landed sibling DragonStrafe::Alloc 0x00743CF0 preamble
#include "engine/NCreatureMode_CModeDragonFlying.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* FABLE_FASTCALL CModeDragonFlying::Alloc(CThing& thing)
{
    return new CModeDragonFlying(thing);
}
}