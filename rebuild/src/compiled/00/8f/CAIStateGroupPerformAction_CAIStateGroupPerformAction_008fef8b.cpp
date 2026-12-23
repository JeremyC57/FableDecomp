// CAIStateGroup_PerformAction::CAIStateGroup_PerformAction() -- the CAIStateGroup_ScriptingBase<CAIStateGroupBase> constructor (0x008FE95B), then this
//   class's vtable 0x0128B398; returns this
// Leaf: ??0CAIStateGroup_PerformAction@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FEF8B, 18 bytes: push esi ; mov esi,ecx ; call 0x008FE95B ; vptr store ; mov eax,esi ; pop esi ; ret.
// Identity: vftable 0x0128B398 (RTTI .?AVCAIStateGroup_PerformAction@@); ??0CAIStateGroup_PerformAction@@QAE@XZ is in one PDB name set (FableWin); Ego_r +
//   FableWin mark it public compiler-generated (R1): this row is the implicit ctor's out-of-line COMDAT, declared through the header opt-in.
// Callee (agent BEH63, the PerformAction unit): the base ctor ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ (one PDB, protected);
//   was ??0CInterestingToVillagersDef@N_008fe95b@@QAE@XZ (a propagated chunk label on a local stand-in). Model: engine/CAIStateGroup_PerformAction.h
//   add-only opt-in FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION (the real class on the shared template).
// TU: this TU stores the vptr, so VC7.1 emits the class vftable and its ??_G (slot 0, 0x008FEF9D) here as COMDATs. Size-optimised module: the ??_G's
//   `pop ecx` after operator delete is /Os (under /O2 it is `add esp,4`, 30 v 28 bytes); the ctor's bytes are the same under both.
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT
#define FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION
#include "engine/CAIStateGroup_PerformAction.h"

inline CAIStateGroup_PerformAction::CAIStateGroup_PerformAction()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CAIStateGroup_PerformAction(); }
#pragma inline_depth()
}
