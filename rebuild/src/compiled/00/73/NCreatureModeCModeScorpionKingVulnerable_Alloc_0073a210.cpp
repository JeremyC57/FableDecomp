// NCreatureMode::CModeScorpionKingVulnerable::Alloc(CThing& thing) -- the mode registry factory: a new CModeScorpionKingVulnerable for `thing` (operator new(0xb8) 0x00BFEA1A,
//   null-checked, then the constructor 0x008D8120), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeScorpionKingVulnerable@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073A210, 34 bytes: push esi ; push 0xb8 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeScorpionKingVulnerable::CModeScorpionKingVulnerable(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeScorpionKingVulnerable@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeScorpionKingVulnerable@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x008D8120.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCREATUREMODE_ALLOC
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode_CModeScorpionKingVulnerable.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* __fastcall CModeScorpionKingVulnerable::Alloc(CThing& thing)
{
    return new CModeScorpionKingVulnerable(thing);
}
}