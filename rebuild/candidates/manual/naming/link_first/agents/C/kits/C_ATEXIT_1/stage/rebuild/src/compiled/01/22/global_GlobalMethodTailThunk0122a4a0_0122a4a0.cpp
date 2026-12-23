// dynamic atexit destructor of CShaderStats::NoneStr -- destroys the static CShaderStats::NoneStr at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A4A0, 10 bytes: b9 40 c4 3b 01 e9 36 46 77 ff (the `_$E2` the initializer row 0x01223CC0 registers with _atexit).
// Name: `dynamic atexit destructor for '`anonymous namespace'::CShaderStats::NoneStr'' (Ego_r.pdb, FableWin.pdb).
//   The static: CShaderStats::NoneStr (0x013BC440), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x01223CC0's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/22/staticinit_CShaderStatsNoneStr_01223cc0.cpp"
