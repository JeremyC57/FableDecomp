//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004aac10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"


inline long CScriptThing::MsgHowLongWasExpressionPerformed() const
{
    const CScriptThing* imp = PImp.Data;
    if (!imp)
        return 0;
    return imp->MsgHowLongWasExpressionPerformed();
}

// Request a selectable copy for the virtual table.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
long ReferenceMsgHowLongWasExpressionPerformed(const CScriptThing& thing)
{
    return thing.CScriptThing::MsgHowLongWasExpressionPerformed();
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
