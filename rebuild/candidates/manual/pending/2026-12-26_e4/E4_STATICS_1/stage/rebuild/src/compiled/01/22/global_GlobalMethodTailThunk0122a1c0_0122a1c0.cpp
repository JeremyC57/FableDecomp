// dynamic atexit destructor of `anonymous namespace'::SThingNullName -- destroys the static `anonymous namespace'::SThingNullName at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A1C0, 10 bytes: b9 cc af 3b 01 e9 16 49 77 ff (the `_$E2` the initializer row 0x0121F740 registers with _atexit).
// Name: no PDB names the exit procedure of this static; the static has its name from Ego_r.pdb and FableWin.pdb.
//   The static: `anonymous namespace'::SThingNullName (0x013BAFCC), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F740's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_gCCharString013bafcc_0121f740.cpp"
