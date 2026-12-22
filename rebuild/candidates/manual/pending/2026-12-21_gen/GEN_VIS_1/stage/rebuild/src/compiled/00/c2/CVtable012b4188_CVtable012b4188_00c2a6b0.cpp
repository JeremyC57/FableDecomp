// CReleaseEmitterVisitor::CReleaseEmitterVisitor(CAllocationKey* owner) -- stores vtable 0x012B4188 and the held owner at +0x4
// Leaf: ??0CReleaseEmitterVisitor@@QAE@PAUCAllocationKey@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A6B0, 18 bytes, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 0 of the table it stores is landed as CReleaseEmitterVisitor::Visit, which reads the owner at +0x4.
// TU: its only caller 0x00C2A840 needs this body in its own unit (register use), so both functions come from that unit, included below (the Option S form).
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was ??0CVtable_012b4188@@QAE@PAX@Z.
#include "../src/compiled/00/c2/CUnprovenCollectionOwner00C2A840_ApplyFilter_00c2a840.cpp"
