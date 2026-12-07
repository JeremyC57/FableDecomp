// std::vector<long>::vector(size_type n, const long& value, const allocator<long>& a) -- STLport fill constructor: allocate n
//   4-byte slots and fill them with value
// Leaf: ??0?$vector@JV?$allocator@J@std@@@std@@QAE@IABJABV?$allocator@J@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00512630, 91 bytes, `ret 0Ch` (thiscall: n, the value reference, the allocator).
// Identity: element long. Typed caller CTCInventoryAbilities::CTCInventoryAbilities 0x005F3C33 (`push 0x14 ; lea ecx,[esi+0x148]`)
//   builds the first vector member, Ego_r.pdb ExperienceSpentOnAbilities (std::vector<long>); the binder 0x00F3BDD0 already spells
//   this symbol at 0x00512630. Retail has no identical-COMDAT folding (agent DEF33's masked byte search finds identical 4-byte fill
//   bodies at several addresses), so this body is one instantiation. Catalog label "Vector_InitFromValue" is descriptive.
// Callee: malloc 0x00BFEA0E (`__cdecl`) through the inline allocator::allocate of the expanded _Vector_base(n, a).
// Body: stlport/fable_containers.h vector(size_type n, const _Tp& value, const _Alloc& a) : _Vector_base(n, a)
//   { _M_finish = uninitialized_fill_n(_M_start, n, value); } (POD: fill_n, the value re-read through the reference every pass).
// Port (agent DEF34): was a row-local std model instantiated as vector<unsigned long> (self ??0?$vector@KV?$allocator@K@std@@...,
//   on the old "one COMDAT shared by every 4-byte instantiation" reading); now the shared stlport/fable_containers.h, explicit
//   instantiation of this constructor only.
#include "stlport/fable_containers.h"

template std::vector<long, std::allocator<long> >::vector(size_t, const long&, const std::allocator<long>&);
