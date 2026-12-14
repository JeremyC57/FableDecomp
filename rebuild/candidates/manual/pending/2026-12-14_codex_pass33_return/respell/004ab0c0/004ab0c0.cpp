// Leaf: ?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

inline void CScriptThing::SetToKillOnLevelUnload(bool kill)
{
    CScriptThing* imp = PImp.Data;
    if (imp)
        imp->SetToKillOnLevelUnload(kill);
}

// This member also appears inline in script units. Keep its selectable copy.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
void ReferenceSetToKillOnLevelUnload(CScriptThing& thing, bool kill)
{
    thing.CScriptThing::SetToKillOnLevelUnload(kill);
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
