// NScript::CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>::CPredicate_And(const CPredicate_And&)
// -- implicit copy constructor of the three-term script predicate: own vtable, the nested two-term
// predicate copied inline (its vtable, then its two CIsThingAlive terms), then the third term
// Leaf: ??0?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z
// Inline-budget: #pragma inline_depth(0) in MakeCopy -- the copy constructor is wanted as a function; without it `new T(other)` expands it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF6F40, length 85 bytes (+ int3 padding).
// Callee: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x3).
// Vtables (script module, no RTTI): 0x012F6628 = this instantiation, 0x012E1B70 = the nested two-term predicate (its own copy
// constructor @ 0x00EF5C00 is expanded here), 0x012C32F0 = CIsThingAlive.
// The class names come from the operator&& instantiation @ 0x00C1C810.
// Layout: vptr, nested predicate +0x04 (vptr, CIsThingAlive +0x08 / +0x18), CIsThingAlive +0x28 (0x38 bytes).
// The deeper instantiations @ 0x00EF6FE0 / 0x00EF7060 call this copy (it is past the inliner's size budget).
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"

namespace NScript {
typedef CPredicate_And<CIsThingAlive, CIsThingAlive> CPredicate_And2;
typedef CPredicate_And<CPredicate_And2, CIsThingAlive> CPredicate_And3;

namespace {
// Scaffolding, never called: the copy constructor is implicit, so only a use of it makes VC7.1 write it.
template <class T> T* MakeCopy(const T& other)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    return new T(other);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}

template CPredicate_And3* MakeCopy(const CPredicate_And3&);
}
}
