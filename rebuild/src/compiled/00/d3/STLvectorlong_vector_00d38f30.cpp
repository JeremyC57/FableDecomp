// std::vector<long>::vector(size_type n) -- STLport sized constructor of a long vector: allocate n elements through the base and
//   zero them
// Leaf: ??0?$vector@JV?$allocator@J@std@@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D38F30, 58 bytes, thiscall, one stack argument (`ret 4`), returns this.
// Identity: FableWin.pdb ??0?$vector@JV?$allocator@J@std@@@std@@QAE@I@Z (one PDB: the only scalar 4-byte-integer vector(size_type)
//   instance in its script-module COMDAT region), the spelling the landed caller CQ_FireHeartScript::RunVillagerComments 0x00D38D20
//   binds here (call at 0x00D38D48, `vector<long> v(NumberOfVillagers)`). The catalog "std_vector_AllocatePointers" is descriptive.
// Callee: _Vector_base<long,allocator<long> >::_Vector_base(size_t, const allocator<long>&) @ 0x0050FA40, out of line (ruling R35-1):
//   FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY declares the base constructor only, so the TU calls it as retail does (0x00D38F3E).
// Shape: speed TU (no pragma). STLport 4.6 `explicit vector(size_type n) : _Vector_base(n, allocator_type())
//   { _M_finish = uninitialized_fill_n(_M_start, n, _Tp()); }`; the POD fill is fill_n's loop, which VC7.1 turns into `rep stosd`
//   (unsigned n: `test ; jbe`) and the end pointer `lea eax,[edx+ebx*4]`. The allocator temporary lives in the dead argument slot.
// Port (agent DEF36): was a row-local one-argument template model (self ??0?$vector@J@std@@QAE@I@Z); now the shared
//   stlport/fable_containers.h, explicit instantiation of this constructor only.
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#include "stlport/fable_containers.h"

template std::vector<long, std::allocator<long> >::vector(size_t);
