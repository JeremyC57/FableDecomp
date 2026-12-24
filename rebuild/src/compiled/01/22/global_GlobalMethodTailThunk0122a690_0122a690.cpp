// dynamic atexit destructor of SymbolHeaderDir -- destroys the static SymbolHeaderDir at exit (??1CWideString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A690, 10 bytes: b9 d4 a7 3c 01 e9 76 0e 77 ff (the `_$E2` the initializer row 0x01224030 registers with _atexit).
// Name: NBankFileManager::`dynamic atexit destructor for 'SymbolHeaderDir'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?SymbolHeaderDir@NBankFileManager@@3VCWideString@@A (0x013CA7D4), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01224030's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/22/staticinit_NBankFileManagerSymbolHeaderDir_01224030.cpp"
