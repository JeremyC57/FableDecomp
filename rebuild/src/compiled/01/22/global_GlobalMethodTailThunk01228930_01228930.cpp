// `dynamic atexit destructor for 'GGame'' -- destroys the static GGame at exit (??1CInitBaseClass@@UAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228930, 10 bytes: b9 d0 83 3b 01 e9 d6 1a 77 ff (the `_$E2` the initializer row 0x01219F00 registers with _atexit).
// Name: Ego_r.pdb release\global_data.obj proc 8 / FableWin.pdb debug\global_data.obj proc 28: `dynamic atexit destructor for 'GGame'' (two PDBs; the objects agree).
//   The static: ?GGame@@3VCGame@@A (0x013B83D0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP9; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01219F00's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228930@@YIXXZ, ??1CInitBaseClass@@UAE@XZ, ?GGame@@3VCGame@@A).
#include "../src/compiled/01/21/StaticInitialization_DynamicInitializerGGame_01219f00.cpp"
