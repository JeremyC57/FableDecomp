// Leaf: ??0CScriptModuleDollyThing@NCameraModes@@QAE@PAVCThing@@ABVC3DVector@@AAM@Z
// NCameraModes::CScriptModuleDollyThing::CScriptModuleDollyThing(CThing* thing, const C3DVector& dolly_vector, float& time_for_360_turn) -- CScriptModuleBase, the thing at +0x4c, this class's vtable, the vector copied to +0x50..+0x58, the float at +0x5c
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AAEF0, length 55 bytes.
// Callees: CScriptModuleBase::CScriptModuleBase @ 0x005ED070. Vtable 0x01278188 = NCameraModes::CScriptModuleDollyThing (rtti-vtables.tsv). Shape: the thing store
// precedes the vtable store, the three words of the vector go through ecx/edx/eax, the float last; `this` is returned, `ret 0Ch`. The chunk label
// "CEngineScenePrimitiveStatsEnumerator" is propagated.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#include "engine/NCameraModes_CScriptModuleDollyThing.h"

namespace {
// Scaffolding, not retail: Fable.exe has the constructor of the class body out of line here; this call, with inlining off, makes the compiler emit it.
// Internal to this file; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(CThing* a0, const C3DVector& a1, float& a2) { return new NCameraModes::CScriptModuleDollyThing(a0, a1, a2); }   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes its copy
#pragma inline_depth()
}
