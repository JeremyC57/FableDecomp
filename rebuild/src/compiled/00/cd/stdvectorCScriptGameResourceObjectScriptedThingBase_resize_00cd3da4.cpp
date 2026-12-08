// std::vector<CScriptGameResourceObjectScriptedThingBase>::resize(unsigned int) -- STLport vector<T>::resize(n): forwards to resize(n, T()) with a default-constructed 16-byte element temporary
// Leaf: ?resize@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD3DA4, 41 bytes, thiscall, `ret 4`. Frame pointer kept in a size-optimised TU
// (`push dword ptr [ebp+8]`, `leave`): the pragmas below, as the earlier local-model row and the landed WB_Guard rows 0x00E16E00 /
// 0x00E17320 (which emit the same COMDAT with the same pragmas) set them.
// Callees: 0x007E72A0 element constructor, 0x00CD3CCB vector::resize(size_type, const T&), 0x007E74D0 element destructor.
//
// The manifest label `CPersistContext::Transfer<CAnimationSet>` is propagated and wrong. The callers (0x00CCC73B, 0x00CCCA4F,
// 0x00CCD1C6 inside RunCutsceneMacro 0x00CBFB7D) zero a three-pointer local (first/last/end) and call this with a count: it is the
// one-argument STLport `resize(size_type n) { resize(n, T()); }`, emitted out of line. The two-argument resize @ 0x00CD3CCB is the
// STLport body (`n < size() ? erase(begin()+n, end()) : insert(end(), n-size(), x)`, 16-byte elements).
// Identity (respell, chunk 639): the element is CScriptGameResourceObjectScriptedThingBase -- ctor 0x007E72A0 and virtual dtor
// 0x007E74D0 (vtable 0x0127094C) are the handle class of FollowerHandles in CQ_FireHeartScript (0x00D3A050, Ego_r.pdb member type
// vector<CScriptGameResourceObjectScriptedThingBase>), and 0x00CD3CCB is that vector's resize(size_type, const T&).
// The temporary is passed as the constructor's returned `this` (`push eax`); the module is built without C++ exceptions (no EH frame
// around the temporary).
//
// Re-port (2026-12-08, nf135 remedy for 0x00D6D080): the body is the shared STLport header's one-argument resize, emitted as a pick-any
// COMDAT like every includer's copy (0x00CBFB7D, 0x00E16E00, 0x00E17320, 0x00D6D080), instead of a strong explicit specialisation of
// a row-local vector model. The element and vector come from their shared headers; the header opt-ins select what this TU calls out of
// line: the element's ctor / dtor COMDATs (OUTOFLINE_CTOR / OUTOFLINE_DTOR) and resize(n, x) 0x00CD3CCB (RESIZE_VALUE_DECL_ONLY).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_containers.h"
// VC7.1 compiles end-of-TU template instances in the optimize mode in effect at the end of the TU (EXTRA_RULES NF409), so these
// row pragmas, placed after the includes, give the instance retail's frame-pointer size-mode body.
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline one-argument resize so this object emits it out
// of line as a pick-any COMDAT (retail's 0x00CD3DA4 is that COMDAT; GOTCHAS nf86 / nf88 / nf135). Internal to this TU; never called.
void (std::vector<CScriptGameResourceObjectScriptedThingBase>::* ReferenceResize())(std::vector<CScriptGameResourceObjectScriptedThingBase>::size_type)
{
    return &std::vector<CScriptGameResourceObjectScriptedThingBase>::resize;
}
}
