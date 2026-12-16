// `dynamic atexit destructor for 'gIME'' -- destroys the static gIME at exit (?Shutdown@CIME@NUISystem@@QAEXXZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012288B0, 10 bytes: b9 d8 7c 3b 01 e9 06 c9 1d ff (the `_$E2` the initializer row 0x01219E90 registers with _atexit).
// Name: Ego_r.pdb release\IME.obj proc 38 / FableWin.pdb debug\IME.obj proc 57: `dynamic atexit destructor for 'gIME'' (two PDBs; the objects agree).
//   The static: ?gIME@@3VCIME@NUISystem@@A (0x013B7CD8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP5; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01219E90's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (_$E2, ?Shutdown@CIME@NUISystem@@QAEXXZ, ?gIME@@3VCIME@NUISystem@@A).
#include "../src/compiled/01/21/global_dynamicinitializerforgIME_01219e90.cpp"
