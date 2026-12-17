// dynamic atexit destructor of the temporary bound to NFire::OPINION_SOURCE_DEF_NAME -- destroys the TU-local `_$S2` (0x013BADD8) at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E3
// Retail: Fable.exe @ 0x01229B40, 10 bytes: b9 d8 ad 3b 01 e9 96 4f 77 ff (the `_$E3` the initializer row 0x0121EF70 registers with _atexit).
// Name: the compiler's own TU-local names (coordinator ruling (b), PLAN5 lane C): `_$E3` is the atexit destructor VC7.1 emits for the
//   lifetime-extended temporary `_$S2` that the reference NFire::OPINION_SOURCE_DEF_NAME binds; both are retail's names, never given a
//   descriptive name. reloc_bindings holds `_$S2 013badd8` and `_$E3 01229b40`, both witnessed by 0x0121EF70.
// Initializer / atexit pair unit (kit P5C_EP_1; PLAN4 ruling R1, the EP7 anonymous route; EXTRA_RULES "static initializer / atexit pairs";
//   the NF234 precedent 0x0121A2DC / 0x01228AF1): VC7.1 emits the temporary's atexit destructor only in the TU that binds the reference,
//   so this row is an Option S thin row of the initializer 0x0121EF70's unit: it includes that file below and has no code of its own.
//   Was a stand-in (?GlobalMethodTailThunk_01229b40@@YIXXZ, ?Invoke@AutoTinyThunkTarget@@QAEXXZ, ?g_AutoTinyThunkObject_013badd8@@3UAutoTinyThunkTarget@@A).
#include "../src/compiled/01/21/NFire_EOPINIONSOURCEDEFNAME_0121ef70.cpp"
