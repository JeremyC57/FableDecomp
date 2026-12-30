// `dynamic atexit destructor for 'CAIBrain::StateGroupInfo'' -- destroys the static CAIBrain::StateGroupInfo at exit (??1CAIStateGroupInfo@@QAE@XZ)
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122A20A, 23 bytes: 68 3b e9 8f 00 68 cb 00 00 00 6a 08 68 08 b0 3b 01 e8 e0 71 1d ff c3 (the `_$E2` the initializer row 0x0121F86F registers with _atexit).
// Name: Ego_r.pdb release\ai_brain_tables.obj proc 754 / FableWin.pdb debug\ai_brain_tables.obj proc 1217: `dynamic atexit destructor for 'CAIBrain::StateGroupInfo'' (two PDBs; the objects agree).
//   The static: ?StateGroupInfo@CAIBrain@@0QBVCAIStateGroupInfo@@B (0x013BB008), defined by the initializer row's TU.
// Initializer / atexit pair unit (kit P4B_EP6; PLAN4 ruling R1; EXTRA_RULES "static initializer / atexit pairs"; the NF234 precedent
//   0x0121A2DC / 0x01228AF1): VC7.1 emits a static's atexit destructor only in the TU that defines the static, so this row is an Option S
//   thin row of the initializer 0x0121F86F's unit: it includes that file below and has no code of its own. In a per-row link both objects
//   define the static (the static-pair rule's known LNK2005); in the one-object-per-unit link they are one object.
//   Was a stand-in (_$E2, ??1CAIStateGroupInfo@@QAE@XZ, ??_I@YGXPAXIHP6EX0@Z@Z, ?StateGroupInfo@CAIBrain@@0QBVCAIStateGroupInfo@@B).
#include "../src/compiled/01/21/CAIBrain_dynamicinitializerforStateGroupInfoobjectsymbolE_0121f86f.cpp"
