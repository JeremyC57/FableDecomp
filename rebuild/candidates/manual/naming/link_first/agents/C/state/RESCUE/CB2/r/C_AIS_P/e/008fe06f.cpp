// CAIStateGroup_MinionReactToNoise::CAIStateGroup_MinionReactToNoise() -- base CAIStateGroupBase() then this class's vtable
// Leaf: ??0CAIStateGroup_MinionReactToNoise@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FE06F, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],offset CAIStateGroup_MinionReactToNoise::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008FD255 runs, then the compiler stores this class's vtable (0x0128A104
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_MinionReactToNoise::Alloc 0x00900B01 writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupMinionReactToNoise_Alloc_00900b01.cpp"
