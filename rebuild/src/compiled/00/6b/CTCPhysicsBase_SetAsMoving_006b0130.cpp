// CTCPhysicsBase::SetAsMoving(bool)
// Leaf: ?SetAsMoving@CTCPhysicsBase@@QAEX_N@Z
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?SetAsMoving@CTCPhysicsBase_Methods@@QAEX_N@Z (the row-local
//   CTCPhysicsBase_Methods carrier on the flat default class, reinterpret_cast views of `sub` and the +0x3C flag byte); now defined
//   on the real class of engine/CTCPhysicsBase.h (FABLE_RETAIL_CTCPHYSICSBASE + its _SETASMOVING / _APPLYACCELERATION declaration opt-in, the preamble of the landed 0x006AFCA0 siblings):
//   GetParentThing() (CTCBase ParentThing +0x04), the PDB bool:1 Moving.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B0130, oracle length 32 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; call CThing::SetAsFrameUpdated ; mov al,[esi+3Ch] ; xor al,[esp+8] ; mov cl,[esi+3Ch] ; and al,1 ; xor cl,al ; mov [esi+3Ch],cl ; pop esi ; ret 4
// engine/CTCPhysicsBase.h: +0x04 parent CThing (retail-only member `sub`), +0x3C bitfield group
// (PDB: OldMoving..., bool:1). Marks the owning thing as updated this frame (0x004C7C40,
// manifest: CThing::SetAsFrameUpdated) and writes bit 0 of the flag byte, which is the live
// "moving" bit; the xor/and/xor sequence is VC7.1's single-bit bitfield store.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETASMOVING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"

void CTCPhysicsBase::SetAsMoving(bool moving)
{
    GetParentThing().SetAsFrameUpdated();
    Moving = moving;
}
