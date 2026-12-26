// CAIStateGroup_BirdStartled::CAIStateGroup_BirdStartled() -- base CAIStateGroup_FlyingThingBase() then this class's vtable
// Leaf: ??0CAIStateGroup_BirdStartled@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FD8B2, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase ; mov dword ptr [esi],offset CAIStateGroup_BirdStartled::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x009126C0 runs, then the compiler stores this class's vtable (0x012896C0
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_BirdStartled::Alloc 0x008FF90E writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/8f/CAIStateGroupBirdStartled_Alloc_008ff90e.cpp"
