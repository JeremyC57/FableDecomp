// dynamic atexit destructor of REACTION_MANAGER_DEF_INSTANTIATION_NAME -- destroys the static REACTION_MANAGER_DEF_INSTANTIATION_NAME at exit (??1CCharString@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x012295E0, 10 bytes: b9 c8 ab 3b 01 e9 f6 54 77 ff (the `_$E2` the initializer row 0x0121E460 registers with _atexit).
// Name: `anonymous namespace'::`dynamic atexit destructor for 'REACTION_MANAGER_DEF_INSTANTIATION_NAME'' (Ego_r.pdb, FableWin.pdb).
//   The static: ?REACTION_MANAGER_DEF_INSTANTIATION_NAME@?A0x84f2406a@@3VCCharString@@A (0x013BABC8), defined by the initializer row's TU.
// Initializer / atexit pair unit (PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121E460's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
#include "../src/compiled/01/21/staticinit_REACTIONMANAGERDEFINSTANTIATIONNAME_0121e460.cpp"
