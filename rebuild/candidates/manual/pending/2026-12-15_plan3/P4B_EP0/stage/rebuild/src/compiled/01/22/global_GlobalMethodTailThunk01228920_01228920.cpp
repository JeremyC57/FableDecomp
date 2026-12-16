// `dynamic atexit destructor for 'GVersionString'' -- destroys the static GVersionString at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228920, 10 bytes: b9 e0 85 3b 01 e9 b6 61 77 ff (the `_$E2` the initializer row 0x01219F20 registers with _atexit).
// Name: Ego_r.pdb release\global_data.obj proc 7 / FableWin.pdb debug\global_data.obj proc 30: `dynamic atexit destructor for 'GVersionString'' (two PDBs; the objects agree).
//   The static: ?GVersionString@@3VCCharString@@A (0x013B85E0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP0; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01219F20's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228920@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b85e0@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_GVersionString_01219f20.cpp"
