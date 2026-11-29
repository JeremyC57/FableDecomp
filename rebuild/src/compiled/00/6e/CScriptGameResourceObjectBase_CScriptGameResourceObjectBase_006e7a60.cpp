// CScriptGameResourceObjectBase::CScriptGameResourceObjectBase() -- base CBaseObject() then this class's vtable
// Leaf: ??0CScriptGameResourceObjectBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E7A60, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseIntelligentPointer::CBaseIntelligentPointer ; mov dword ptr [esi],offset CScriptGameResourceObjectBase::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A380 runs, then the compiler stores this class's vtable (0x0126008C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Header port (HP4, 2026-11-29; the whole-set LNK2005 v 0x006E70A0, HP1 RULINGS "existing duplicates"): the row's local class model
//   is replaced by engine/CScriptGameResourceObjectBase.h, whose implicit default ctor is the retail body (the header notes: the default
//   ctor 0x006E7A60 is `call CBaseObject() 0x0099A380; mov [esi],0x0126008C`). Every includer that constructs the class emits it as a
//   pick-any COMDAT (0x006E70A0 does), so this row emits it pick-any too instead of a strong out-of-line copy (GOTCHAS nf86 / nf88).
// Fidelity: scaffolding, not retail: a placement new of the class compiled with inline expansion off makes this object emit the
//   implicit constructor out of line (pick-any). Internal to this TU; never called.
#define FABLE_RETAIL_BASE_OBJECT
#include <new>
#include "engine/CScriptGameResourceObjectBase.h"

namespace {
#pragma inline_depth(0)
void ReferenceScriptGameResourceObjectBaseCtor(void* where)
{
    new (where) CScriptGameResourceObjectBase;
}
#pragma inline_depth()
}
