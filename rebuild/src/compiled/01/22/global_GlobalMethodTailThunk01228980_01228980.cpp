// `dynamic atexit destructor for 'GForceStartingHolySite'' -- destroys the static GForceStartingHolySite at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228980, 10 bytes: b9 6c 86 3b 01 e9 86 2b 77 ff (the `_$E2` the initializer row 0x01219FE0 registers with _atexit).
// Name: Ego_r.pdb release\command_line.obj proc 88 / FableWin.pdb debug\command_line.obj proc 65: `dynamic atexit destructor for 'GForceStartingHolySite'' (two PDBs; the objects agree).
//   The static: ?GForceStartingHolySite@@3VCWideString@@A (0x013B866C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP3; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01219FE0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228980@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b866c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_GForceStartingHolySite_01219fe0.cpp"
