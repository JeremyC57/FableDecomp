// dynamic atexit destructor of REACTION_MANAGER_DEF_INSTANTIATION_NAME -- destroys the static REACTION_MANAGER_DEF_INSTANTIATION_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01228B98, 10 bytes: b9 98 87 3b 01 e9 3e 5f 77 ff (the `_$E2` the initializer row 0x0121A36C registers with _atexit).
// Name: no PDB atexit proc found for REACTION_MANAGER_DEF_INSTANTIATION_NAME; the row keeps its oracle name.
//   The static: ?REACTION_MANAGER_DEF_INSTANTIATION_NAME@?A0xa18cf01a@@3VCCharString@@A (0x013B8798), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121A36C's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01228b98@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013b8798@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_REACTIONMANAGERDEFINSTANTIATIONNAME_0121a36c.cpp"
