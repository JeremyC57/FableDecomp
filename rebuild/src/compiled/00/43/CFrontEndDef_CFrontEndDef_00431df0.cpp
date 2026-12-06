// CFrontEndDef::CFrontEndDef() -- the compiler-generated default constructor: the def bases, then the CFrontEndDef members
// Leaf: ??0CFrontEndDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431DF0, 60 bytes, thiscall, plain `ret` (no retail caller: the implicit ctor's kept COMDAT).
// Name: FableWin.pdb ??0CFrontEndDef@@QAE@XZ (one PDB set: proven); stores vftable 0x01230FBC (RTTI .?AVCFrontEndDef@@ : CParentDefClassBase).
// R1 form (agent DEF13, 2026-12-06, PRIORITY def14 / def12_pdcbG ruling 4): Ego_r.pdb and FableWin.pdb both mark CFrontEndDef's default ctor
//   compiler-generated (CFrontEndDef(0) [public compiler-generated] in both type records), so the class declares none: Option S thin row of the
//   landed CFrontEndDef::Alloc 0x00433080 (engine/CFrontEndDef.h, no ctor declaration), whose `new CFrontEndDef` makes the TU emit the implicit
//   ctor's COMDAT ??0CFrontEndDef@@QAE@XZ in retail's form (symeq-identical to the DEF12 declared-ctor row). The owner is unchanged; the header's
//   FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL opt-in has no user after this row.
#include "../src/compiled/00/43/CFrontEndDef_Alloc_00433080.cpp"
