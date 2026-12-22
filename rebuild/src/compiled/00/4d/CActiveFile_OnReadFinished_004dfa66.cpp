// std::vector<CMultiStaticMeshEntryDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCMultiStaticMeshEntryDef@@V?$allocator@VCMultiStaticMeshEntryDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DFA66, 35 bytes, thiscall; size TU
// Identity: its only caller is the deleting destructor of CMultiStaticMeshDef 0x004E3210 (+0x28); byte twin of the landed _M_clear 0x004EB80E.
// Callees: __destroy_aux<CMultiStaticMeshEntryDef*> 0x004DA655 (__fastcall range destructor), free 0x00BFEA14. Form of the landed 0x004533E3.
// B_SH_SORT_SKELMORPH (2026-12-22): was a cdecl stand-in. Bytes unchanged.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CMultiStaticMeshEntryDef.h"
#pragma optimize("s", on)
template std::vector<CMultiStaticMeshEntryDef>::~vector();
