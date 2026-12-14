// Leaf: ?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/EAIStateGroupType.h"

inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const
{
    const CScriptThing* imp = PImp.Data;
    if (!imp)
        return AI_STATE_NONE;
    return imp->GetCurrentStateGroupType();
}

// Request a selectable copy for the virtual table.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
EAIStateGroupType ReferenceGetCurrentStateGroupType(const CScriptThing& thing)
{
    return thing.CScriptThing::GetCurrentStateGroupType();
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
