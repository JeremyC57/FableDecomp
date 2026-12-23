// dynamic atexit destructor of g_CCharString_013bad28 -- destroys the static g_CCharString_013bad28 at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012299B0, 10 bytes: b9 28 ad 3b 01 e9 26 51 77 ff (the `_$E2` the initializer row 0x0121ECA0 registers with _atexit).
// Name: no PDB atexit proc found for g_CCharString_013bad28; the row keeps its oracle name.
//   The static: ?g_CCharString_013bad28@@3VCCharString@@A (0x013BAD28), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121ECA0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_gCCharString013bad28_0121eca0.cpp"
