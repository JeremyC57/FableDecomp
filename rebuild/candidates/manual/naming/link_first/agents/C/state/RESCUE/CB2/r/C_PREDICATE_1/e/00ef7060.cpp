// NScript::CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>::CPredicate_And(const CPredicate_And&)
// -- implicit copy constructor of the five-term script predicate: own vtable, the nested four-term
// predicate copied inline (its vtable, the three-term predicate by a call @ 0x00EF6F40, its fourth term), then the fifth term
// Leaf: ??0?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z
// Inline-budget: #pragma inline_depth(0) in MakeCopy -- the copy constructor is wanted as a function; without it `new T(other)` expands it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF7060, length 78 bytes (+ int3 padding).
// Callees: the three-term copy constructor @ 0x00EF6F40, CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x2).
// Vtables (script module, no RTTI): 0x012F678C = this instantiation, 0x012F6780 = the nested four-term predicate (its copy
// @ 0x00EF6FE0 is expanded here), 0x012C32F0 = CIsThingAlive.
// The class names come from the operator&& instantiation @ 0x00C1C810.
// Layout: vptr, nested predicate +0x04 (0x4c bytes), CIsThingAlive +0x50 (0x60 bytes).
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
typedef CPredicate_And<CPredicate_And4, CIsThingAlive> CPredicate_And5;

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

// Scaffolding, never called: names the complete destructor, which Fable.exe has as a function of its own (0x00EF6DE0). With this
// reference VC7.1 writes the deleting destructor in the vtable as Fable.exe has it (0x00EF6EA0, 30 bytes).
template <class T> void End(T& predicate) { predicate.T::~T(); }

template void End(CPredicate_And5&);
template CPredicate_And5* MakeCopy(const CPredicate_And5&);
}
}
