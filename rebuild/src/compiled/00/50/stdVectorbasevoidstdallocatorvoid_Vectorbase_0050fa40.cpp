// std::_Vector_base<long,std::allocator<long> >::_Vector_base(size_t n, const allocator<long>& a) -- STLport vector base sized
//   constructor: null the three pointers, malloc n longs (none for zero), finish = start, end of storage = start + n
// Leaf: ??0?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@IABV?$allocator@J@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0050FA40, 56 bytes, thiscall `ret 8` (n and the allocator reference; returns this). A speed TU
//   (`add esp,4`, one `xor eax,eax` zero register shared by the three stores and the null block).
// Identity (ruling R35-1 (a), 2026-12-07): its only reference is the call at 0x00D38F3E in vector<long>::vector(size_type) 0x00D38F30
//   (FableWin.pdb ??0?$vector@JV?$allocator@J@std@@@std@@QAE@I@Z, one PDB; bound there by the landed 0x00D38D20), and STLport's
//   `class vector : public _Vector_base<_Tp,_Alloc>` makes this the _Vector_base<long> instance. The PDBs are Dinkumware builds, so no
//   PDB spells any STLport _Vector_base; the spelling is the one that template structure gives. Retail has no identical-COMDAT folding
//   here (the same 56-byte instruction sequence sits at its own address 0x004CD9D0, _Vector_base<unsigned long>), so this address
//   is that one instance. Was self _Vector_base<void*> on the old "one COMDAT shared by every 4-byte instantiation (ICF)" reading,
//   which 0x004CD9D0 contradicts.
// Callee: malloc 0x00BFEA0E (`__cdecl`, `add esp,4`) through the inline allocator::allocate (`n ? malloc(n * 4) : 0`).
// Body: stlport/fable_containers.h _Vector_base(size_t n, const _Alloc& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
//   { _M_start = _M_end_of_storage.allocate(n); _M_finish = _M_start; _M_end_of_storage._M_data = _M_start + n; }
// Port (agent DEF36): was a row-local std model (allocator / _STLP_alloc_proxy / _Vector_base) instantiated for void*; now the shared
//   stlport/fable_containers.h, explicit instantiation of this constructor only (precedent 0x005D82F3, which is /Os; this TU is not).
#include "stlport/fable_containers.h"

template std::_Vector_base<long, std::allocator<long> >::_Vector_base(size_t, const std::allocator<long>&);
