// std::vector<CMultiStaticMeshEntryDef>::_M_clear() -- STLport 4.6 _vector.h `void _M_clear() { _Destroy(_M_start, _M_finish); _M_end_of_storage.deallocate(_M_start, ...); }`:
//   the range destructor __destroy_aux<CMultiStaticMeshEntryDef*> 0x004DA655 (out of line, __fastcall), then the block freed (free 0x00BFEA14)
// Leaf: ?_M_clear@?$vector@VCMultiStaticMeshEntryDef@@V?$allocator@VCMultiStaticMeshEntryDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EB80E, 35-byte shape, size TU; called by 0x004EB6E7 and 0x004EE137.
// Identity (LF21, LF21_MCLEAR_1; EXTRA_RULES "vector::_M_clear access"): the landed callers bind this address as the vector's _M_clear: 0x004EB6E7
//   (vector<CMultiStaticMeshEntryDef>::operator=, protected spelling IAE) and 0x004EE137 (_M_insert_overflow, row-local public QAE spelling, respelt to IAE in
//   this kit); the callee __destroy_aux<CMultiStaticMeshEntryDef*> 0x004DA655 (landed) fixes the element type. The vector's ~vector has the same bytes (the
//   VECDTOR twin pattern); the bindings place _M_clear here. STLport declares _M_clear protected (stlport/fable_containers.h), so the
//   spelling is IAE. STLport library name placed by its callers' bindings (no PDB set holds STLport instance names).
// Model: stlport/fable_containers.h with the identical-copy opt-ins (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE / _AUX_FASTCALL_DECL, the
//   LF21_VECDTOR_1 form); size-TU pragma after the includes (GOTCHAS F519-3).
// Was the stand-in free function ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z over a local model (group-1 collision).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMultiStaticMeshEntryDef.h"
#pragma optimize("s", on)
template void std::vector<CMultiStaticMeshEntryDef>::_M_clear();
