// `dynamic atexit destructor for 'ACTION_POINT_BED_START_NAME'' -- destroys the static ACTION_POINT_BED_START_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229850, 10 bytes: b9 b0 ac 3b 01 e9 86 52 77 ff (the `_$E2` the initializer row 0x0121EA00 registers with _atexit).
// Name: Ego_r.pdb release\external_name_definitions.obj proc 85 / FableWin.pdb debug\external_name_definitions.obj proc 85: `dynamic atexit destructor for 'ACTION_POINT_BED_START_NAME'' (two PDBs; the objects agree).
//   The static: ?ACTION_POINT_BED_START_NAME@@3VCCharString@@B (0x013BACB0), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP1; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121EA00's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229850@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bacb0@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_ACTIONPOINTBEDSTARTNAME_0121ea00.cpp"
