// dynamic atexit destructor of REACTION_MANAGER_DEF_INSTANTIATION_NAME -- destroys the static REACTION_MANAGER_DEF_INSTANTIATION_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A490, 10 bytes: b9 a8 c3 3b 01 e9 46 46 77 ff (the `_$E2` the initializer row 0x01223C90 registers with _atexit).
// Name: no PDB atexit proc found for REACTION_MANAGER_DEF_INSTANTIATION_NAME; the row keeps its oracle name.
//   The static: ?REACTION_MANAGER_DEF_INSTANTIATION_NAME@?A0x3e36fd4e@@3VCCharString@@A (0x013BC3A8), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01223C90's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a490@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bc3a8@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_REACTIONMANAGERDEFINSTANTIATIONNAME_01223c90.cpp"
