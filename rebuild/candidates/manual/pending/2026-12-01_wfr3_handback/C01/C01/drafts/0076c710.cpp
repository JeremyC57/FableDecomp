// std::vector<std::vector<AttackParticleAndEndPoints> >::push_back(const std::vector<AttackParticleAndEndPoints>&) -- placement-copy at _M_finish when there is room (12-byte
//   elements, copy ctor @ 0x0076A030), else _M_insert_overflow @ 0x0076C590 for one element at the end
// Leaf: ?push_back@?$vector@V?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@V?$allocator@V?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@std@@@2@@std@@QAEXABV?$vector@UAttackParticleAndEndPoints@@V?$allocator@UAttackParticleAndEndPoints@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076C710, thiscall, `ret 4`.
// Retail shape: push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ;
//   call vector<AttackParticleAndEndPoints>::vector(const vector&) ; S: add dword ptr [esi+4],0xc ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ;
//   push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call _M_insert_overflow ; pop esi ; ret 4
// wfr3 C01 (u18): was the stand-in member ?PushBack_CElement12_...@CRetailVector_CElement12_...@@ over local 12-byte element and vector
//   models. Identity: the element copy ctor 0x0076A030 is FableWin.pdb ??0?$vector@UAttackParticleAndEndPoints@@ ... @std@@QAE@ABV01@@Z (the landed 0x0076A030 self) and
//   the growth insert 0x0076C590 is the landed std::vector<std::vector<AttackParticleAndEndPoints> >::_M_insert_overflow (its Leaf names this element), so this is
//   that vector's STLport push_back. Shape: the header's STLport push_back, explicitly instantiated; _M_insert_overflow declared only
//   (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY) and the element copy ctor kept out of line by a declaration-only explicit
//   specialization.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/AttackParticleAndEndPoints.h"
template<> std::vector<AttackParticleAndEndPoints >::vector(const std::vector<AttackParticleAndEndPoints >& x);   // 0x0076A030
template void std::vector<std::vector<AttackParticleAndEndPoints > >::push_back(const std::vector<AttackParticleAndEndPoints >&);
