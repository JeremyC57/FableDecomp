// CAnimComponentCombatComboChain::CAnimComponentCombatComboChain() -- default constructor: the counted-pointee root starts at reference count 1, then the class vtable; ComboStage / ComboID are left to SetDefaultValue / the loaders
// Leaf: ??0CAnimComponentCombatComboChain@@QAE@XZ
// Retail: Fable.exe @ 0x005DF6B0, 16 bytes, thiscall, plain `ret` (`mov eax,ecx` first: a constructor).
// Identity (proven): stores vtable 0x012556E8 = CAnimComponentCombatComboChain (rtti-vtables.tsv; RTTI bases
// CAnimComponentBase @0 -> CIVCountedPointeeBase @0); Ego_r.pdb names exactly one constructor,
// ??0CAnimComponentCombatComboChain@@QAE@XZ. No direct caller (the factories inline it; the xref at 0x0061F308 is not a
// code reference): an out-of-line COMDAT.
// Callees: none.
// Shape: the inlined root constructor's IVRefCount = 1 store precedes the vtable store; the bases' own vtable stores are
// dead and dropped (as the landed sibling CAnimComponentStrikeResponseAnim() 0x005DF900).
// The body stands in the class (engine/CAnimComponentCombatComboChain.h). FableWin.pdb has the function behind its first user
//   CAnimationEntry::StatRegisterClass, between the functions made on demand; in Fable.exe it stands among them too, before GetType 0x005DF6C0 and Alloc 0x005DF6D0.
// Thin row: the file of Alloc 0x005DF6D0 makes the function.
#include "../src/compiled/00/5d/CAnimComponentCombatComboChain_Alloc_005df6d0.cpp"
