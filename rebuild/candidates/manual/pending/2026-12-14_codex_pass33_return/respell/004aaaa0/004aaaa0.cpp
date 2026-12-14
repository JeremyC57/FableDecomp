// Leaf: ?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"

inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const
{
    const CScriptThing* imp = PImp.Data;
    if (!imp)
        return SCRIPT_AI_PRIORITY_LOWEST;
    return imp->GetCurrentScriptPriority();
}

// Request a selectable copy for the virtual table.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
EScriptAIPriority ReferenceGetCurrentScriptPriority(const CScriptThing& thing)
{
    return thing.CScriptThing::GetCurrentScriptPriority();
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
