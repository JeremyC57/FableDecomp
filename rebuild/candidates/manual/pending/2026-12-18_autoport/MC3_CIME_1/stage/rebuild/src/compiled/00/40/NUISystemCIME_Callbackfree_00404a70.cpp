// NUISystem::CIME::Callback_free(void* memory) -- ImeUi free hook: hand the block back to the CRT free
// Leaf: ?Callback_free@CIME@NUISystem@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00404A70, 8 bytes, static __fastcall (memory in ecx): `push ecx ; call free ; pop ecx ; ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?Callback_free@CIME@NUISystem@@SIXPAX@Z (public static). The only reference is CIME::Initialise
//   0x00405650, which stores it into the ImeUi free hook 0x0143CF08 next to Callback_malloc 0x00404A60 (landed, the same shape).
// Callee: free @ 0x00BFEA14 (MSVCR71 import thunk). New manifest row (missing-code round, kit MC3_CIME_1).
#define FABLE_RETAIL_CIME
#define FABLE_RETAIL_CIME_CALLBACKS
#define FABLE_RETAIL_CIME_CALLBACKS_HOOKS
#include "fable_ime.h"
extern "C" void __cdecl free(void* memory);              // 0x00BFEA14
namespace NUISystem {
void FABLE_FASTCALL CIME::Callback_free(void* memory)
{
    free(memory);
}
}
