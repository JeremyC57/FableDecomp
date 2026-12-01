#pragma optimize("s",on)
// CTCPhysicalShieldSpell::Alloc(CThing&) -- factory: new CTCPhysicalShieldSpell(owner)
// Leaf: ?Alloc@CTCPhysicalShieldSpell@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D4C88, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x54 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCPhysicalShieldSpell::CTCPhysicalShieldSpell ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCPhysicalShieldSpell) = 0x54 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x0079E5F0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape.
// wfn1 WN1A (2026-12-01): ported onto engine/CTCPhysicalShieldSpell.h (the FABLE_RETAIL_BRIAR_ROSE branch, Ego_r / FableWin layout,
//   sizeof 84 asserted): the row is Ego_r.pdb / FableWin.pdb ?Alloc@CTCPhysicalShieldSpell@@SIPAVCTCBase@@AAVCThing@@@Z (public static
//   __fastcall, returns CTCBase*; was the free ?CTCPhysicalShieldSpell_Alloc@@YI..PAVCThing@@ stand-in) and the constructor 0x0079E5F0 is
//   ??0CTCPhysicalShieldSpell@@QAE@AAVCThing@@@Z (was the pointer-taking stand-in ??0CClass_0079e5f0 / local model). CTCBase is the
//   only base (offset 0): the upcast adds no code.
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/C3DVector.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCPhysicalShieldSpell.h"

CTCBase* __fastcall CTCPhysicalShieldSpell::Alloc(CThing& owner)
{
    return new CTCPhysicalShieldSpell(owner);
}
