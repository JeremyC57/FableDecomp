// `dynamic atexit destructor for 'SHOT_CREATION_POINT'' -- destroys the static SHOT_CREATION_POINT at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229870, 10 bytes: b9 b8 ac 3b 01 e9 66 52 77 ff (the `_$E2` the initializer row 0x0121EA40 registers with _atexit).
// Name: Ego_r.pdb release\external_name_definitions.obj proc 87 / FableWin.pdb debug\external_name_definitions.obj proc 87: `dynamic atexit destructor for 'SHOT_CREATION_POINT'' (two PDBs; the objects agree).
//   The static: ?SHOT_CREATION_POINT@@3VCCharString@@B (0x013BACB8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP5; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121EA40's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229870@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bacb8@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_SHOTCREATIONPOINT_0121ea40.cpp"
