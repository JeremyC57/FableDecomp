// Leaf: ?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const
{
    const CScriptThing* imp = PImp.Data;
    if (!imp)
        return false;
    return imp->MsgPerformedAnyNonAggressiveSpecialAbility();
}
