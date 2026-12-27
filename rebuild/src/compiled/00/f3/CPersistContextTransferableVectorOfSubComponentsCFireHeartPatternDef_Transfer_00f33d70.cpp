// CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Transfer(CPersistContext& context, long index) -- forwards to element `index`'s virtual Transfer(CPersistContext&) (slot 18, +0x48)
// Leaf: ?Transfer@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAEXAAVCPersistContext@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F33D70, a slot of the no-RTTI vtable at 0x01301C40
// (slots: Size, Resize, AreDefaultValsApplied, SetDefaultValsApplied, Transfer -- the PDB method set of
// CPersistContext_TransferableVectorOfSubComponents<T>, mangled `?Transfer@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@...`).
// The wrapper is the one the "FHPatterns" vector (Transfer 0x00F33B90 builds this wrapper for its text-load arm).
// Element: CFireHeartPatternDef, 0x34 bytes in retail (Ego_r.pdb says 60: its STLport vector members are 12 bytes in
// retail, 16 in the PDB). The manifest label `CPersistContext_TransferableVector::vfunc_N` is propagated.
// Layout: engine/CDefClassBase.h (Ego_r.pdb): three one-bit members Setup, Template, DefaultValsApplied at +0x24; DefaultValsApplied is bit 2
//   (the retail `shr al,2` / `and dl,4`).
// Shape: plain virtual call through the element (thiscall, context pushed, `ret 8`).
// TU: Option S thin row of 0x00F33D00 Size, whose file writes the class table 0x01301C40 and with it this function. Included below with no code of its own.
#include "../src/compiled/00/f3/CPersistContextTransferableVectorOfSubComponentsCFireHeartPatternDef_Size_00f33d00.cpp"
