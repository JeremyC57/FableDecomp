// std::vector<CShoveHaPennyRegionDef>::_M_clear() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ?_M_clear@?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EAF10 (size-optimised def TU, unaligned start), thiscall: push the tag address,
//   edx = finish, ecx = start, call 0x004DA5FE (the __fastcall range destructor __destroy_aux<CShoveHaPennyRegionDef*>), then
//   `if (start) free(start)` (0x00BFEA14).
// Identity (wfn4 F-WN3A-4): the STLport 4.6 protected member vector<CShoveHaPennyRegionDef>::_M_clear (stl/_vector.h), the grow path
//   of vector<CShoveHaPennyRegionDef>::operator= 0x004EAE1E calls it; the same body as ~vector<CShoveHaPennyRegionDef> 0x004DF9EF.
//   std-scoped, in no PDB set (the PDBs are Dinkumware builds): descriptive-by-library, as the landed vector<CInputEvent>::_M_clear
//   0x009F6850.
// Respell (wfn4 F-WN3A-4): was the stand-in free function ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z (shared with 0x004EABC2,
//   catalog _global::StdList_Dtor_004eaf10) calling 0x004DA5FE as ?AutoTinyFinishRead_004da5fe@@YIXPAX0PAD@Z; now the header's
//   STLport member, explicitly instantiated in the 0x004DF9EF form (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL,
//   FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "fable_string.h"
#include "engine/CTavernGameShoveHaPennyDef.h"
#pragma optimize("s", on)

template void std::vector<CShoveHaPennyRegionDef>::_M_clear();
