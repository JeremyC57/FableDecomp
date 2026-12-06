// CControlsDef::CControlsDef() -- the compiler-generated default constructor: the def bases, then the empty Controls vector
// Leaf: ??0CControlsDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00430430, 60 bytes, thiscall, plain `ret` (no retail caller: the implicit ctor's kept COMDAT).
// Name: FableWin.pdb ??0CControlsDef@@QAE@XZ (one PDB set: proven); stores vtable 0x01230E84 (RTTI .?AVCControlsDef@@ : CParentDefClassBase).
// R1 form (agent DEF13, 2026-12-06, PRIORITY def14 / def12_pdcbG ruling 4): Ego_r.pdb and FableWin.pdb both mark CControlsDef's default ctor
//   compiler-generated (CControlsDef(0) [public compiler-generated] in both type records), so the class declares none. Option S thin row of the
//   ported CControlsDef::Alloc 0x00432180 (same unit): its `new CControlsDef` makes the TU emit the implicit ctor's COMDAT in retail's 60-byte
//   form (byte compare 0 diffs). Was DEF12's declared-ctor port over the same shared CParentDefClassBase.h (the class declaration moved to the
//   owner row unchanged, plus its Alloc).
#include "../src/compiled/00/43/CControlsDef_Alloc_00432180.cpp"
