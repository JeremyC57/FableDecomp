// std::vector<std::vector<ParticleAndEndPoints> >::push_back(const std::vector<ParticleAndEndPoints>&) -- placement-copy at _M_finish when there is room (12-byte
//   elements, copy ctor @ 0x0076A0A0), else _M_insert_overflow @ 0x0076C470 for one element at the end
// Leaf: ?push_back@?$vector@V?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@std@@V?$allocator@V?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@std@@@2@@std@@QAEXABV?$vector@UParticleAndEndPoints@@V?$allocator@UParticleAndEndPoints@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076C6D0, thiscall, `ret 4`.
// Retail shape: push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ;
//   call vector<ParticleAndEndPoints>::vector(const vector&) ; S: add dword ptr [esi+4],0xc ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ;
//   push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call _M_insert_overflow ; pop esi ; ret 4
// wfr3 C01 (u19): was the stand-in member ?PushBack_CElement12_...@CRetailVector_CElement12_...@@ over local 12-byte element and vector
//   models. Identity: the element copy ctor 0x0076A0A0 is FableWin.pdb ??0?$vector@UParticleAndEndPoints@@ ... @std@@QAE@ABV01@@Z (the landed 0x0076A0A0 self) and
//   the growth insert 0x0076C470 is the landed std::vector<std::vector<ParticleAndEndPoints> >::_M_insert_overflow (its Leaf names this element), so this is
//   that vector's STLport push_back. Shape: the header's STLport push_back, explicitly instantiated; _M_insert_overflow declared only
//   (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY) and the element copy ctor kept out of line by a declaration-only explicit
//   specialization.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/ParticleAndEndPoints.h"
template<> std::vector<ParticleAndEndPoints >::vector(const std::vector<ParticleAndEndPoints >& x);   // 0x0076A0A0
template void std::vector<std::vector<ParticleAndEndPoints > >::push_back(const std::vector<ParticleAndEndPoints >&);
