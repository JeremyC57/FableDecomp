// std::vector<CPrizeScoreDef>::_M_clear() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ?_M_clear@?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EABC2 (size-optimised def TU, unaligned start), thiscall: push the tag address,
//   edx = finish, ecx = start, call 0x004DA5E2 (the __fastcall range destructor __destroy_aux<CPrizeScoreDef*>), then
//   `if (start) free(start)` (0x00BFEA14).
// Identity (wfn4 F-WN3A-4): the STLport 4.6 protected member vector<CPrizeScoreDef>::_M_clear (stl/_vector.h: _Destroy, then
//   deallocate the block), the grow path of vector<CPrizeScoreDef>::operator= 0x004EAAD0 calls it (and landed 0x004EDD13 binds it as
//   _M_clear of vector<CPrizeScoreDef>); the same body as ~vector<CPrizeScoreDef> 0x004DF9CC. std-scoped, in no PDB set (the PDBs are
//   Dinkumware builds): descriptive-by-library, as the landed vector<CInputEvent>::_M_clear 0x009F6850.
// Respell (wfn4 F-WN3A-4): was the stand-in free function ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z (shared with 0x004EAF10,
//   catalog _global::StdList_Dtor_004eabc2) calling 0x004DA5E2 as ?AutoTinyFinishRead_004da5e2@@YIXPAX0PAD@Z; now the header's
//   STLport member, explicitly instantiated in the 0x004DF9CC form: the range destructor is the /Gr out-of-line COMDAT
//   (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is expanded
//   (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CPrizeScoreDef.h"
#pragma optimize("s", on)

template void std::vector<CPrizeScoreDef>::_M_clear();
