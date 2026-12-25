// NCreatureMode::CModeBerserk::Alloc(CThing&) -- factory: new CModeBerserk(owner)
// Leaf: ?Alloc@CModeBerserk@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00742A80, oracle length 31 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x74 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CModeBerserk::CModeBerserk ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CModeBerserk) = 0x74 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x007409C0 on it with the
// argument, returning the new object (or null). One of 18 bodies of this shape.
// Name: Ego_r.pdb + FableWin.pdb + Ego_d.pdb; CTCCreatureModeManager::RegisterModes 0x0073B130 already calls it by this name.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeBerserk.h in place of the local copy.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeBerserk.h"
CTCCreatureModeManager::CModeBase* __fastcall NCreatureMode::CModeBerserk::Alloc(CThing& thing)
{
    return new CModeBerserk(thing);
}
