// CASoundReceiver::CASoundReceiver() -- base CBase() then this class's vtable
// Leaf: ??0CASoundReceiver@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AACF40, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClass::CBaseClass ; mov dword ptr [esi],offset CASoundReceiver::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A2D0 runs, then the compiler stores this class's vtable (0x0129E754
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Naming (kit C_SOUNDMGR_1, 2026-12-25): the compiler's own constructor, written in the file of 0x00AAD020, whose constructor expands it (Option S). Nothing in
// Fable.exe calls it.
#include "../src/compiled/00/aa/CSoundReceiverLH_CSoundReceiverLH_00aad020.cpp"
