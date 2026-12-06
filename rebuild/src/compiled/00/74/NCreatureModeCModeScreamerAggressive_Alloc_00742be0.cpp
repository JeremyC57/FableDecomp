// NCreatureMode::CModeScreamerAggressive::Alloc(CThing& thing) -- the mode registry factory: a new CModeScreamerAggressive for `thing` (operator new(0x84) 0x00BFEA1A,
//   null-checked, then the constructor 0x007412B0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeScreamerAggressive@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00742BE0, 34 bytes: push esi ; push 0x84 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeScreamerAggressive::CModeScreamerAggressive(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeScreamerAggressive@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x007412B0.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_VTABLE
#define FABLE_RETAIL_CMODESCREAMERAGGRESSIVE_ALLOC_DECLS
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode_CModeScreamerAggressive.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* __fastcall CModeScreamerAggressive::Alloc(CThing& thing)
{
    return new CModeScreamerAggressive(thing);
}
}