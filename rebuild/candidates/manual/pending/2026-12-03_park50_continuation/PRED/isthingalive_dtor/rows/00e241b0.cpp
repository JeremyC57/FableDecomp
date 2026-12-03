// NScript::CIsThingAlive::~CIsThingAlive() -- this class's vtable (0x012C32F0), the CScriptThing member at +4 destroyed inline (its vtable 0x01238C8C, the counted block at +0xc released: destroy and delete at zero, both words cleared, CBaseClass::~CBaseClass @ 0x0099A2E0), then the functor base's vtable (0x012C2FF4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E241B0, length 84 bytes.
// Leaf: ??1CIsThingAlive@NScript@@UAE@XZ
// Identity (naming wave 26, c693 queue): Ego_r.pdb + FableWin.pdb ??1CIsThingAlive@NScript@@UAE@XZ (labels_naming_wave9 / labels_chunk571);
//   engine/CIsThingAlive.h (vtable 0x012C32F0: operator() 0x00CDF120, Clone 0x00CDF130, scalar deleting dtor 0x00CDF160 -> this body); the
//   final store is NScript::CPredicateBase's vtable 0x012C2FF4 (engine/CPredicateBase.h, inline destructor).
// Port (park50 P50PRED, 2026-12-03; GOTCHAS nf86 / nf88, the SFX 0x00884B60 form): the body is the header's inline destructor
//   (engine/CIsThingAlive.h, FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50, the GuardChatter 0x00DA71E0 block) over the engine CScriptThing
//   (inline empty ~CScriptThing, FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31) and CCountedPointer models, so this object emits it as the
//   same pick-any COMDAT every includer emits (0x00DA71E0, 0x00D6A360 and the other header-inline script rows). It was an out-of-line
//   definition over a row-local CScriptThing / CCountedPointer model: a NoDuplicates COMDAT that those pick-any copies clash with at link
//   (LNK2005).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"

namespace {
// Fidelity: scaffolding, not retail: a non-virtual (qualified) call of the header's inline destructor, so this object emits the
// destructor out of line as a pick-any COMDAT (retail's 0x00E241B0). Internal to this TU; never called.
void ReferenceIsThingAliveDestructor(NScript::CIsThingAlive& predicate)
{
    predicate.NScript::CIsThingAlive::~CIsThingAlive();
}
}
