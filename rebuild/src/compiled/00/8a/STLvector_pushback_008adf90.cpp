// std::vector::push_back(const CScriptThing& x) -- append a script thing (placement copy with a counted-pointer reference) or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ADF90, length 72 bytes (+ int3 padding), `ret 4`.
// Identity: 38 callers across the script interface (0x008A8208 ... 0x00E622A4, e.g. the landed
//   CGameScriptInterface::GetAllCreaturesExcludingHero 0x008A89D0 inlines the same push_back). The catalog label
//   "Vector_PushBack_ScriptThing" is descriptive.
// Callees: vector<CScriptThing>::_M_insert_overflow @ 0x008AD5F0 (thiscall; position, x, the empty __false_type tag by
//   reference, fill length 1, at-end true).
// Shape: STLport 4.x `push_back`: `new (_M_finish) CScriptThing(x)` (placement null test, vtable 0x01238C8C, the
//   CCountedPointer copy constructor adding a reference) then `++_M_finish` (`add dword ptr [ecx+4],0Ch`); the
//   overflow call homes the empty tag in x's live argument slot, which VC7.1 does only with _M_insert_overflow's body
//   visible in the TU: the STLport body of stlport/fable_containers.h, kept out of line, is that body and equals 0x008AD5F0.
// Flags: /Gr
// Calling convention: the range helpers 0x008AC140 / 0x008AC180 that 0x008AD5F0 calls take first / last in ecx / edx.
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR           // ??_G 0x004AB170 has the destructor expanded
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
namespace {
// Fidelity: scaffolding, not retail: the helper of the home row 0x004AB170. A qualified destructor call, never called itself. Without it
// ~CScriptThing's first use is ??_GCScriptThing, whose member destructor then stays a call (46 bytes); with it ??_G expands the whole
// destructor as 0x004AB170 does (87 bytes). The home row's inline_depth(0) is not needed here (measured: same bytes without it).
void ReferenceScriptThingDestructor(CScriptThing& thing)
{
    thing.CScriptThing::~CScriptThing();
}
}
template void std::vector<CScriptThing>::push_back(const CScriptThing&);
