// Leaf: ??0CScriptThing@@QAE@ABV0@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the script owners inline this copy and emit the same selectable body.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other)
    : CBaseClass(other), PImp(other.PImp) {}

namespace {
// Fidelity: scaffolding, not retail. A constructor has no address-of expression.
// A qualified copy at depth zero makes VC7.1 emit the selectable body.
#pragma inline_depth(0)
CScriptThing ReferenceScriptThingCopy(const CScriptThing& thing)
{
    return thing;
}
#pragma inline_depth()
}
