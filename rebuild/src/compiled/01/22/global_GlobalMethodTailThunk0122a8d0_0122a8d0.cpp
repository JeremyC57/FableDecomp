// `anonymous namespace'::`dynamic atexit destructor for 'OPEN_BRACKET'' -- destroys the static OPEN_BRACKET at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A8D0, 10 bytes: b9 48 aa 3c 01 e9 06 42 77 ff (the `_$E2` the initializer row 0x012241D0 registers with _atexit).
// Name: Ego_r.pdb .\Release\lib_console2.obj proc 143 / FableWin.pdb .\Debug\lib_console2.obj proc 489: `anonymous namespace'::`dynamic atexit destructor for 'OPEN_BRACKET'' (two PDBs; the objects agree).
//   The static: ?OPEN_BRACKET@?A0x42e2ffa8@@3VCCharString@@A (0x013CAA48), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP7; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x012241D0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_0122a8d0@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013caa48@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/22/staticinit_OPENBRACKET_012241d0.cpp"
