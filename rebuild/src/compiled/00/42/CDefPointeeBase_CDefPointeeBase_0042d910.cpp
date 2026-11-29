// CDefPointeeBase::CDefPointeeBase() -- base CResource() then this class's vtable
// Leaf: ??0CDefPointeeBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042D910, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CResource::CResource ; mov dword ptr [esi],offset CDefPointeeBase::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x009FBEC0 runs, then the compiler stores this class's vtable (0x01230BA0
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x0042D910): the constructor is the implicit one of engine/CDefPointeeBase.h (CResource
//   base, own vtable; the Codex pass 31 row 0x00625160 emits it pick-any from there, EQ to this address), so this object emits it as a
//   pick-any COMDAT, not a strong copy (the local CResource / CDefPointeeBase models are gone).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include <new>
#include "engine/CDefPointeeBase.h"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf86 / nf88; the 0x004371A0 / 0x0041C780 form): a placement construction through the
//   header's inline constructor with inline expansion switched off for this one helper, so this object emits the constructor out of line
//   as a pick-any COMDAT. Internal to this TU (hashed name); never called.
#pragma inline_depth(0)
void ReferenceDefPointeeCtor(void* where)
{
    new (where) CDefPointeeBase;
}
#pragma inline_depth()
}
