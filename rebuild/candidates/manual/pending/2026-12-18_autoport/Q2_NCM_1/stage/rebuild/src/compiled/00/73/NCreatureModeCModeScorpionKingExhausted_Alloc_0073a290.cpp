// Leaf: ?Alloc@CModeScorpionKingExhausted@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// NCreatureMode::CModeScorpionKingExhausted::Alloc(CThing&) -- factory: new CModeScorpionKingExhausted(owner)
// Naming (PLAN7 Q2, 2026-12-18): the constructor now takes the reference, the PDB spelling ??0CModeScorpionKingExhausted@NCreatureMode@@QAE@AAVCThing@@@Z
//   of 0x008D82B0 (Ego_r + FableWin; was the pointer form ...@@QAE@PAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073A290, oracle length 34 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x80 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CModeScorpionKingExhausted::CModeScorpionKingExhausted ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CModeScorpionKingExhausted) = 0x80 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x008D82B0 on it with the
// argument, returning the new object (or null). One of 18 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCreatureModeManager.h"      // CTCCreatureModeManager::CModeBase, the factory's PDB return type
class CThing;

// engine/NCreatureMode.h declares neither class, so the local model is wrapped in its namespace in place.
namespace NCreatureMode {
struct CModeScorpionKingExhausted {
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0x80];       // sizeof(CModeScorpionKingExhausted) = 0x80
    CModeScorpionKingExhausted(CThing& owner);                   // 0x008D82B0
};
}

// Naming (N3 S1_NST1): Ego_r + FableWin ?Alloc@CModeScorpionKingExhausted@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// (tc_creature_mode_manager.obj): the static factory of the class nested in namespace NCreatureMode, as its ctor 0x008D82B0 is spelt; the new
// mode is returned as its CTCCreatureModeManager::CModeBase (offset 0); the constructor takes the owner pointer it already took.
CTCCreatureModeManager::CModeBase* __fastcall NCreatureMode::CModeScorpionKingExhausted::Alloc(CThing& thing)
{
    return (CTCCreatureModeManager::CModeBase*)new CModeScorpionKingExhausted(thing);
}