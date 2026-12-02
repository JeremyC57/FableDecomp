// std::vector<Coin>::push_back(const Coin& x) -- STLport: copy-construct at `finish` when there is room (Coin's out-of-line copy constructor @ 0x008EFF40), else regrow through _M_insert_overflow @ 0x008F0450 for one element at the end
// Leaf: ?push_back@?$vector@VCoin@@V?$allocator@VCoin@@@std@@@std@@QAEXABVCoin@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F0570, oracle length 59 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ; call Coin::Coin(const Coin&) ; S: add dword ptr [esi+4],0x3c ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call _M_insert_overflow ; pop esi ; ret 4
// Identity (wfr3 C06 u13; was the generated stand-in CRetailVector_CElement60_008eff40::PushBack_CElement60_008eff40_008f0570): FableWin.pdb
//   ?push_back@?$vector@VCoin@@V?$allocator@VCoin@@@std@@@std@@QAEXABVCoin@@@Z (one PDB). The 60-byte element is Ego_r.pdb Coin
//   (engine/Coin.h; the copy constructor ??0Coin@@QAE@ABV0@@Z 0x008EFF40 is the target's self), the regrow call is
//   ?_M_insert_overflow@?$vector@VCoin@@V?$allocator@VCoin@@@std@@@std@@IAEXPAVCoin@@ABV3@ABU__false_type@2@I_N@Z, the self of the landed
//   row 0x008F0450 (its __false_type tag temporary homed in this function's dead argument slot).
// Shape: the header's STLport push_back, explicitly instantiated (the landed 0x004DF9CC / 0x005BC0D3 form); _M_insert_overflow is a
//   declaration (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY), so the TU emits no copy of the 0x008F0450 body.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY        // _M_insert_overflow declared only: the call binds the landed 0x008F0450 (no gained copy)
#include "stlport/fable_containers.h"
#include "engine/Coin.h"

template void std::vector<Coin>::push_back(const Coin&);
