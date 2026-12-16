// `dynamic atexit destructor for 'NAVIGATION_TRANSITION_POINT'' -- destroys the static NAVIGATION_TRANSITION_POINT at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012297E0, 10 bytes: b9 94 ac 3b 01 e9 f6 52 77 ff (the `_$E2` the initializer row 0x0121E920 registers with _atexit).
// Name: Ego_r.pdb release\external_name_definitions.obj proc 78 / FableWin.pdb debug\external_name_definitions.obj proc 78: `dynamic atexit destructor for 'NAVIGATION_TRANSITION_POINT'' (two PDBs; the objects agree).
//   The static: ?NAVIGATION_TRANSITION_POINT@@3VCCharString@@B (0x013BAC94), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E920's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_012297e0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bac94@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_NAVIGATIONTRANSITIONPOINT_0121e920.cpp"
