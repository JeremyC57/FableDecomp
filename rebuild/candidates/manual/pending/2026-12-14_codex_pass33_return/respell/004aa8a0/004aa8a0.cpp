// Leaf: ?IsEqualTo@CScriptThing@@MBE_NABV1@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

inline bool CScriptThing::IsEqualTo(const CScriptThing& other) const
{
    return false;
}

// This member also appears inline in script units. Keep its selectable copy.
namespace {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
struct ScriptThingAccess : CScriptThing {
    static bool Compare(const ScriptThingAccess& left, const CScriptThing& right)
    {
        return left.CScriptThing::IsEqualTo(right);
    }
};
bool ReferenceIsEqualTo(const ScriptThingAccess& left, const CScriptThing& right)
{
    return ScriptThingAccess::Compare(left, right);
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
}
