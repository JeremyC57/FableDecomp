// CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase() -- default constructor: the CBaseObject base, the CScriptGameResourceObjectScriptedThingBase vtable, and a null PImp counted pointer
// Leaf: ??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E72A0, 26 bytes, thiscall, plain `ret`, returns this.
// Identity: stores vtable 0x0127094C (RTTI .?AVCScriptGameResourceObjectScriptedThingBase@@, bases CScriptGameResourceObjectBase -> CBaseObject (ctor 0x0099A380) -> CBaseClass); Ego_r.pdb ??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ and member PImp (+8); agent950 F014 identified it.
// Shape (family K014, representative 0x006E7B40): out-of-line base ctor, then the vtable store, then the embedded
//   CCountedPointer's inline default ctor zeroing Data/Info through one zero register (a member object with its own
//   inline ctor stores after the vtable).
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x007E72A0): the constructor is the implicit one of engine/CScriptGameResourceObjectScriptedThingBase.h
//   (the header documents ctor and dtor as the implicit members; the Codex pass 31 script rows 0x00D01630 .. 0x00D21B40 emit it pick-any from
//   there, EQ to this address), so this object emits it as a pick-any COMDAT, not a strong copy (the local class model is gone).
#define FABLE_RETAIL_BASE_OBJECT
#include <new>
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

namespace {
// Fidelity: scaffolding, not retail: a two-element array of the header class, so VC7.1 constructs it through the vector constructor
//   iterator and emits the implicit constructor out of line as a pick-any COMDAT (a placement `new` under inline_depth(0) also generates the
//   implicit body at depth 0 and calls the base / counted-pointer constructors: DIFFER, HP1 work/cc). Internal to this TU; never called.
void ReferenceScriptedThingHandleCtor()
{
    CScriptGameResourceObjectScriptedThingBase handles[2];
}
}
