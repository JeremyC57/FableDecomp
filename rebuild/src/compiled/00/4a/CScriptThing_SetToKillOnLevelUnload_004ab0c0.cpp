//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004ab0c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
