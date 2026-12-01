// std::__destroy_aux<CShoveHaPennyRegionDef*>(first, last, const __false_type&) -- STLport's range destroy for a non-trivial element: the
//   element destructor (virtual, vtable slot 0 called with flag 0) on every element of [first, last)
// Leaf: ??$__destroy_aux@PAVCShoveHaPennyRegionDef@@@std@@YIXPAVCShoveHaPennyRegionDef@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA5FE, 28 bytes, size-optimised def TU; __fastcall as the /Gr Lionhead TUs give free
//   template functions: first in ecx, last in edx, the tag by address on the stack (`ret 4`), 0x30-byte elements (sizeof CShoveHaPennyRegionDef).
// Identity (wfn3 F-B1-3 co-row; was the stand-in free function on a row-local Elem, catalog _global::DestroyRange_Elem0x30_004da5fe):
//   called by ~vector<CShoveHaPennyRegionDef> 0x004DF9EF (FableWin.pdb names that caller) and the other CShoveHaPennyRegionDef vector members (0x004DBCFD, 0x004DD641, 0x004EAE1E, 0x004EAF10).
//   The spelling is the one the shared header gives the call (stlport/fable_containers.h, STLport 4.6 _construct.h: the template
//   parameter is the iterator type); std-scoped, in no PDB set (the PDBs are Dinkumware builds).
// Shape: the header's __fastcall __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL), explicitly instantiated.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTavernGameShoveHaPennyDef.h"
#pragma optimize("s", on)

template void __fastcall std::__destroy_aux<CShoveHaPennyRegionDef*>(CShoveHaPennyRegionDef*, CShoveHaPennyRegionDef*, std::__false_type const&);
