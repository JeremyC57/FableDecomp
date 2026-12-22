// std::vector<CDefPointer<const CThingBaseDef> >::_M_clear() -- STLport: destroy [start, finish), then release the block
// Leaf: ?_M_clear@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005B31EC, 35 bytes, thiscall `ret`: `__destroy_aux(start, finish, __false_type())`
//   (0x005B26E9, `__fastcall` -- ecx = first, edx = last, the empty tag by reference in the high byte of the `push ecx`
//   slot, `lea eax,[esp+7]`), then `if (start) free(start)` (0x00BFEA14).
// Identity (was the `__fastcall OnReadFinished(AutoTinyActiveFile*)` stand-in catalogued as StdList_Dtor_005b31ec): its
//   one caller is 0x005B330B in std::vector<CDefPointer<const CThingBaseDef> >::_M_insert_overflow 0x005B3275 (STLport
//   `_M_insert_overflow` ends with `_M_clear(); _M_set(...)`), whose element is the 4-byte CDefPointer (Ego_r.pdb
//   `CDefPointeeBase* Object`); the callee 0x005B26E9 is the element range destroy. Byte twin of the landed
//   std::vector<CAttackHistoryCombo>::_M_clear 0x004F963D (another size TU).
// Shape: STLport 4.x `_M_clear() { _Destroy(_M_start, _M_finish); _M_end_of_storage.deallocate(_M_start,
//   _M_end_of_storage._M_data - _M_start); }` with _Destroy -> __destroy_aux(.., __false_type) and the null-tested
//   deallocate inline (`__forceinline` _Destroy: the size TU otherwise keeps it out of line). The tag has a user-declared
//   constructor (no zero-fill of the temporary).
// B_SH_TATTOO (2026-12-22): the row-local vector model is gone; the row is the explicit instantiation of the shared STLport _M_clear (protected, with the allocator), as 0x005B3275 binds it. Bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;

template void std::vector<CDefPointer<const CThingBaseDef> >::_M_clear();
