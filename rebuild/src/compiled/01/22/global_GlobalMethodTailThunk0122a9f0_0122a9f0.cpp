// `dynamic atexit destructor for 'GScratchBuffer'' -- destroys the static GScratchBuffer at exit (??1CInitBaseClass@@UAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A9F0, 10 bytes: b9 98 b4 3c 01 e9 16 fa 76 ff (the `_$E2` the initializer row 0x01224270 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_global_data.obj proc 6 / FableWin.pdb .\Debug\lib_global_data.obj proc 10: `dynamic atexit destructor for 'GScratchBuffer'' (two PDBs; the objects agree).
//   The static: ?GScratchBuffer@@3VCScratchBuffer@@A (0x013CB498), defined by the initializer row's TU (respelt in P4B_EP9, 641c2ebe6e).
// Initializer / atexit pair unit (kit P4B_STL3; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224270's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a9f0@@YIXXZ, ??1CInitBaseClass@@UAE@XZ, ?GScratchBuffer@@3VCScratchBuffer@@A).
#include "../src/compiled/01/22/StaticInitialization_InitializeCUnprovenGlobal013CB498_01224270.cpp"
