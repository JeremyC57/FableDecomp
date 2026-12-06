// CFrontEndDef::`scalar deleting destructor'(unsigned int) -- the inline ~CFrontEndDef (vptr reset, vAttractModeMovie's ~vector<CCharString>
//   0x00414EA0, ~CParentDefClassBase 0x00430300), then operator delete 0x00BFE9BC when bit 0 of the flags is set; returns this
// Leaf: ??_GCFrontEndDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431E40, 46 bytes, thiscall `ret 4`; slot 0 of ??_7CFrontEndDef@@6B@ 0x01230FBC (RTTI .?AVCFrontEndDef@@).
// Name: Ego_r.pdb ??_GCFrontEndDef@@UAEPAXI@Z (unchanged).
// Option S thin row (agent DEF14, 2026-12-06, PRIORITY def15; DEF13 follow-up): was a row-local CFrontEndDef model whose placement-new helper
//   (the made-up ?ConstructCFrontEndDef@@YAXPAX@Z) emitted an 11-instruction ??0CFrontEndDef copy NEQ to retail 0x00431DF0's 20 (a pick-any
//   COMDAT). The landed CFrontEndDef::Alloc 0x00433080 (engine/CFrontEndDef.h, the R1 implicit ctor inlined) stores the vptr, so its TU emits
//   the vftable and this ??_G COMDAT in retail's form; the row is that TU (as 0x00431DF0, the implicit ctor's COMDAT). The owner is unchanged.
#include "../src/compiled/00/43/CFrontEndDef_Alloc_00433080.cpp"
