// `anonymous namespace'::`dynamic atexit destructor for 'MISSING_EMPTY_TEXT'' -- destroys the static MISSING_EMPTY_TEXT at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x01229AE0, 10 bytes: b9 9c ad 3b 01 e9 26 1a 77 ff (the `_$E2` the initializer row 0x0121EEB0 registers with _atexit).
// Name: Ego_r.pdb release\tc_object_augmentations.obj proc 146 / FableWin.pdb debug\tc_object_augmentations.obj proc 661: `anonymous namespace'::`dynamic atexit destructor for 'MISSING_EMPTY_TEXT'' (two PDBs; the objects agree).
//   The static: ?MISSING_EMPTY_TEXT@?A0xefe3f422@@3VCWideString@@A (0x013BAD9C), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, PLAN5 lane C; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121EEB0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (?GlobalMethodTailThunk_01229ae0@@YIXXZ, ?Invoke_0099b510@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013bad9c@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/staticinit_MISSINGEMPTYTEXT_0121eeb0.cpp"
