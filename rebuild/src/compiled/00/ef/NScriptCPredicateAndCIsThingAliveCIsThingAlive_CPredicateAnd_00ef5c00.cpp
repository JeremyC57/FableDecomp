// NScript::CPredicate_And<CIsThingAlive,CIsThingAlive>::CPredicate_And(const CPredicate_And&) -- copy constructor of the two-term script predicate:
//   own class table, then each CIsThingAlive term copied inline (its table and the out-of-line CScriptThing copy)
// Leaf: ??0?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF5C00, length 59 bytes (+ int3 padding).
// Callee: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x2).
// Vtables (script module, no RTTI): 0x012E1B70 = this instantiation, 0x012C32F0 = CIsThingAlive.
// Layout: vptr, CIsThingAlive First +0x04 (vptr + CScriptThing +0x08), Second +0x14 (0x24 bytes).
// The deeper instantiations 0x00EF6F40 / 0x00EF6FE0 / 0x00EF7060 nest this one. The class template of engine/CPredicate_And.h declares no copy
//   constructor, so the compiler writes it.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include <new>
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
namespace NScript {
typedef CPredicate_And<CIsThingAlive, CIsThingAlive> TPredicate;
}
namespace {
// Refers to the copy constructor, so that this object has it
void* ReferenceCopyConstructor(const NScript::TPredicate& other) { return new NScript::TPredicate(other); }
}
