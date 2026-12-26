// CAIStateGroup_CreatureFindCover::CAIStateGroup_CreatureFindCover() -- base CAIStateGroup_CreatureUseCoverBase() then this class's vtable
// Leaf: ??0CAIStateGroup_CreatureFindCover@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009031DE, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CAIStateGroup_CreatureUseCoverBase::CAIStateGroup_CreatureUseCoverBase ; mov dword ptr [esi],offset CAIStateGroup_CreatureFindCover::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00902FB9 runs, then the compiler stores this class's vtable (0x0128D64C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_CreatureFindCover::Alloc 0x009034B5 writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupCreatureFindCover_Alloc_009034b5.cpp"
