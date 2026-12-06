// NCreatureMode::CModeBriarRoseConcentrate::Alloc(CThing& thing) -- the mode registry factory: a new CModeBriarRoseConcentrate for `thing` (operator new(0xa4) 0x00BFEA1A,
//   null-checked, then the constructor 0x00741EE0), returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeBriarRoseConcentrate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007430D0, 34 bytes: push esi ; push 0xa4 ; mov esi,ecx ; call operator new ; add esp,4 ; test eax,eax ; je N ;
//   push esi ; mov ecx,eax ; call CModeBriarRoseConcentrate::CModeBriarRoseConcentrate(CThing&) ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CModeBriarRoseConcentrate@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed).
//   Constructor ??0CModeBriarRoseConcentrate@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; user-declared in both PDBs' type records, R1_CTOR_FLAGS.tsv), the landed row 0x00741EE0.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCREATUREMODE_ALLOC
#define FABLE_RETAIL_CMODEBRIARROSECONCENTRATE_ALLOC_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode_CModeBriarRoseConcentrate.h"
namespace NCreatureMode {
CTCCreatureModeManager::CModeBase* __fastcall CModeBriarRoseConcentrate::Alloc(CThing& thing)
{
    return new CModeBriarRoseConcentrate(thing);
}
}