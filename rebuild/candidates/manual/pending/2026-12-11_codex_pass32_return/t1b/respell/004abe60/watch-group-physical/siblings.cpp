#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}

inline CScriptThing::CScriptThing(const CScriptThing& other)
    : CBaseClass(other), PImp(other.PImp)
{
}
// The early exit in MsgWhoKilledMe calls the canonical copy constructor.
// The neighbouring MsgWhoHitMe expands the same copy in its early exit.
inline CScriptThing CScriptThing::MsgWhoKilledMe() const
{
    if (PImp.IsNull()) {
#pragma inline_depth(0)
        return *this;
#pragma inline_depth()
    }
    return PImp->MsgWhoKilledMe();
}

CScriptThing CScriptThing::MsgWhoHitMe() const
{
    if (PImp.IsNull())
        return *this;
    return PImp->MsgWhoHitMe();
}
