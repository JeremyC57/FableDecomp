// Leaf: ?IsSneaking@CScriptThing@@UBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"


inline bool CScriptThing::IsSneaking() const
{
    const CScriptThing* imp = PImp.Data;
    if (!imp)
        return false;
    return imp->IsSneaking();
}

// Request a selectable copy for the virtual table.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
bool ReferenceIsSneaking(const CScriptThing& thing)
{
    return thing.CScriptThing::IsSneaking();
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
