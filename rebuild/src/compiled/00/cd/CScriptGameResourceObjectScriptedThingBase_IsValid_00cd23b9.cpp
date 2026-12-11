// CScriptGameResourceObjectScriptedThingBase::IsValid() const -- the scripted-thing handle is valid while it holds an implementation
// Leaf: ?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD23B9, 9 bytes, thiscall, plain `ret`; an unaligned address in the script-helper block.
// Identity (probable): the manifest label C3DMeshInfo::HasPhysicsMesh is propagated (C3DMeshInfo has nothing at +8). The 1,197
//   callers are all quest-script code calling it on CScriptGameResourceObjectScriptedThing handles (the landed callers model it
//   as that handle's method, under the invented name IsScripting); Ego_r.pdb CScriptGameResourceObjectScriptedThingBase has exactly
//   one non-virtual const bool method without arguments, ?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ, and its
//   PImp (CCountedPointer<CScriptGameResourceObjectScriptedThingBase>) Data is the tested +0x08 word.
// Layout: engine/CScriptGameResourceObjectScriptedThingBase.h (vptr +0, +4, PImp Data +0x08, Info +0x0c), included under a layout
//   name so the method can be added (the header carries data members only).
// Shape: a size-optimised TU (unaligned address): `#pragma optimize("s", on)` gives retail's `xor eax,eax ; cmp [ecx+8],eax`.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CScriptGameResourceObjectScriptedThingBase::IsValid strongly
//   out of line (over a local `_Layout` subclass), while its includers (landed 0x00D3A4A0; Codex pass 32 row 0x00DE4710, whose header set
//   this row now uses) define the same body `inline __declspec(noinline)` and emit it as a pick-any COMDAT: LNK2005 in the /FORCE link.
//   engine/CScriptGameResourceObjectScriptedThingBase.h declares IsValid without a body, so the row now spells the includers' text
//   (the 0x00D3A4A0 form) over the shared header and makes this object emit it out of line through an anonymous-namespace helper,
//   so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
//   Was: `#define CScriptGameResourceObjectScriptedThingBase ..._Layout` around the header and a local subclass that declared IsValid.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/TRetVoid.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_RANSOMVICTIMSCRIPT_METHODS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_RansomVictimScript.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
__declspec(noinline)
#endif
inline bool CScriptGameResourceObjectScriptedThingBase::IsValid() const
{
    return !PImp.IsNull();
}

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CScriptGameResourceObjectScriptedThingBase::IsValid out of line as a
// pick-any COMDAT (retail 0x00CD23B9 is that out-of-line copy). Internal to this TU; never called.
bool (CScriptGameResourceObjectScriptedThingBase::* ReferenceIsValid())() const
{
    return &CScriptGameResourceObjectScriptedThingBase::IsValid;
}
}
