// CAllocateEmitterVisitor::CAllocateEmitterVisitor(CAllocationKey* owner) -- stores vtable 0x012B4180 and the held owner at +0x4
// Leaf: ??0CAllocateEmitterVisitor@@QAE@PAUCAllocationKey@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A690, 18 bytes, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 0 of the table it stores is landed as CAllocateEmitterVisitor::Visit, which reads the owner at +0x4.
// TU: its only caller 0x00C2A7F0 needs this body in its own unit (register use), so both functions come from that unit, included below (the Option S form).
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was ??0CVtable_012b4180@@QAE@PAX@Z.
#include "../src/compiled/00/c2/CUnprovenCollectionOwner00C2A7F0_ApplyFilter_00c2a7f0.cpp"
