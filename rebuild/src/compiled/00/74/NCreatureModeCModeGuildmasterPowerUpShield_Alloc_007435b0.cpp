// NCreatureMode::CModeGuildmasterPowerUpShield::Alloc(CThing& thing) -- the mode registry factory: a new CModeGuildmasterPowerUpShield for `thing` (operator new(0x90) 0x00BFEA1A,
//   null-checked, then the constructor 0x00742DA0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeGuildmasterPowerUpShield@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007435B0, 34 bytes: push esi ; push 0x90 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeGuildmasterPowerUpShield::CModeGuildmasterPowerUpShield(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeGuildmasterPowerUpShield@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeGuildmasterPowerUpShield@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x00742DA0.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCREATUREMODE_ALLOC
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode_CModeGuildmasterPowerUpShield.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* __fastcall CModeGuildmasterPowerUpShield::Alloc(CThing& thing)
{
    return new CModeGuildmasterPowerUpShield(thing);
}
}