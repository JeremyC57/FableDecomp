// Leaf: ?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

inline bool CScriptThing::MsgIsKilledBy(const CCharString& name) const
{
    const CScriptThing* imp = PImp.Data;
    if (!imp)
        return false;
    return imp->MsgIsKilledBy(name);
}

// Keep the existing qualified reference. This inline also appears in other units.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
bool ReferenceScriptThingMsgIsKilledBy(const CScriptThing& thing, const CCharString& name)
{
    return thing.CScriptThing::MsgIsKilledBy(name);
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
