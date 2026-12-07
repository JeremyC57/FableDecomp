// CAIStateGroup_ScriptingBase<CAIStateGroupBase>::CAIStateGroup_ScriptingBase() -- the protected default constructor: the CAIStateGroupBase constructor
//   (0x008FD255), NextFrameFireable (+0x14) cleared (before the vtable store in this size-optimised module), then this class's vtable 0x0128B044
// Leaf: ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FE95B, length 22 bytes. Shape: `and dword ptr [esi+14h],0`, the vptr store, `mov eax,esi`.
// Identity (agent BEH63, the PerformAction unit): vftable 0x0128B044's RTTI is .?AV?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@ (slot 0 its
//   ??_G 0x008FEA25); the ctor is ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ in one PDB name set (used as proven, owner 2026-11-30),
//   protected (IAE). Its callers are the PerformAction ctor 0x008FEF8B and the PerformAction Alloc 0x00902021 (inline implicit ctor).
//   Was ??0CAIStateGroup_ScriptingBase@@QAE@XZ on a local padded model (made-up non-template self; 0x008FEF8B bound it as
//   ??0CInterestingToVillagersDef@N_008fe95b@@QAE@XZ, a propagated chunk label). Model: the shared header's template, add-only opt-in
//   FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT (engine/CAIStateGroup_ScriptingBase.h).
// TU: VC7.1 emits the template's vftable and its ??_G (slot 0, 0x008FEA25) as COMDATs in this TU, which stores the vptr (NF467 / Option S form).
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT
#include "engine/CAIStateGroup_ScriptingBase.h"

template<> CAIStateGroup_ScriptingBase<CAIStateGroupBase>::CAIStateGroup_ScriptingBase()
    : CAIStateGroupBase(), NextFrameFireable(0)
{
}
