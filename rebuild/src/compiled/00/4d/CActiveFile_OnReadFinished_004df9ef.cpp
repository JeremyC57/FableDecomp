// std::vector<CShoveHaPennyRegionDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DF9EF (size-optimised def TU, unaligned start), thiscall.
// Retail shape: push the tag address, edx = finish, ecx = start, call 0x004DA5FE (the __fastcall range destructor
//   __destroy_aux<CShoveHaPennyRegionDef*>), then `if (start) free(start)` (0x00BFEA14).
// Identity (wfn3 F-B1-3 co-row; was the stand-in free function ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z, catalog
//   _global::StdList_Dtor_004df9ef): FableWin.pdb
//   ??1?$vector@VCShoveHaPennyRegionDef@@V?$allocator@VCShoveHaPennyRegionDef@@@std@@@std@@QAE@XZ (one PDB). Its only caller is the
//   CTavernGameShoveHaPennyDef scalar deleting destructor 0x004E2D89 on this+0x1A4, the Ego_r.pdb member Regions
//   (vector<CShoveHaPennyRegionDef>); 0x004DA5FE walks 0x30-byte elements (sizeof CShoveHaPennyRegionDef) through their virtual
//   destructor.
// Shape: the header's STLport ~vector, explicitly instantiated (the landed 0x005BC0D3 form): the range destructor is the /Gr
//   out-of-line COMDAT (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "fable_string.h"
#include "engine/CTavernGameShoveHaPennyDef.h"
#pragma optimize("s", on)

template std::vector<CShoveHaPennyRegionDef>::~vector();
