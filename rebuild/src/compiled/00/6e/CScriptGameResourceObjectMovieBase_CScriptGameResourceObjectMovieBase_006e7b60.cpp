// CScriptGameResourceObjectMovieBase::CScriptGameResourceObjectMovieBase() -- default constructor: the CBaseObject base, the CScriptGameResourceObjectMovieBase vtable, and a null PImp counted pointer
// Leaf: ??0CScriptGameResourceObjectMovieBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7B60, 26 bytes, thiscall, plain `ret`, returns this.
// Identity: stores vtable 0x01260EF4 (RTTI .?AVCScriptGameResourceObjectMovieBase@@, bases CScriptGameResourceObjectBase -> CBaseObject (ctor 0x0099A380) -> CBaseClass); Ego_r.pdb ??0CScriptGameResourceObjectMovieBase@@QAE@XZ and member PImp (+8).
// Shape (family K014, representative 0x006E7B40): out-of-line base ctor, then the vtable store, then the embedded
//   CCountedPointer's inline default ctor zeroing Data/Info through one zero register.
// Header port (HP4 form, 2026-12-18, auth11 kit a11_e7b60): the row's local class model is replaced by
//   engine/CScriptGameResourceObjectMovieBase.h, whose implicit default ctor is the retail body. Every includer that constructs the
//   class emits it as a pick-any COMDAT (0x00D9C680 and 0x00DDD430 do, comdat_cmp IDENTICAL to this object's), so this row emits it
//   pick-any too instead of a strong out-of-line copy (GOTCHAS nf86 / nf88; the HEAD strong copy stopped those rows at gate 6b).
// Fidelity: scaffolding, not retail: a placement new of a two-element member array of the class makes VC7.1 construct it through
//   the eh vector constructor iterator with &??0, so this object emits the implicit constructor out of line (pick-any) at normal
//   inline depth. Internal to this TU; never called. (HP4's `#pragma inline_depth(0)` placement form compiles this ctor's own body
//   at depth 0, which calls the CCountedPointer ctor instead of inlining it; an array `new T[2]` makes the vtable slot use ??_E.)
#define FABLE_RETAIL_BASE_OBJECT
#include <new>
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"

namespace {
struct MovieBasePair { CScriptGameResourceObjectMovieBase Movies[2]; };
void ReferenceScriptGameResourceObjectMovieBaseCtor(void* where)
{
    new (where) MovieBasePair;
}
}
