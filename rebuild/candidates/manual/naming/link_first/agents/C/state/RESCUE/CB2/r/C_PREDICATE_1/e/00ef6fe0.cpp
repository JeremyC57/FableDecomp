// NScript::CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>::CPredicate_And(const CPredicate_And&)
// -- implicit copy constructor of the four-term script predicate: own vtable, the nested three-term
// predicate copied by a call (0x00EF6F40), then the fourth CIsThingAlive term inline
// Leaf: ??0?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z
// Inline-budget: #pragma inline_depth(0) in MakeCopy -- the copy constructor is wanted as a function; without it `new T(other)` expands it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF6FE0, length 52 bytes (+ int3 padding).
// Callees: the three-term copy constructor @ 0x00EF6F40, CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90.
// Vtables (script module, no RTTI): 0x012F6780 = this instantiation, 0x012C32F0 = CIsThingAlive.
// The class names come from the operator&& instantiation @ 0x00C1C810.
// Layout: vptr, nested predicate +0x04 (0x38 bytes), CIsThingAlive +0x3c (0x4c bytes).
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
typedef CPredicate_And<CPredicate_And3, CIsThingAlive> CPredicate_And4;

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

// Scaffolding, never called: names the complete destructor, which Fable.exe has as a function of its own (0x00EF6D90). With this
// reference VC7.1 writes the deleting destructor in the vtable as Fable.exe has it (0x00EF6E40, 90 bytes).
template <class T> void End(T& predicate) { predicate.T::~T(); }

template void End(CPredicate_And4&);
template CPredicate_And4* MakeCopy(const CPredicate_And4&);
}
}
