// Leaf: ?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

CScriptThing CScriptThing::MsgWhoKilledMe() const
{
    if (PImp.IsNull())
        return *this;
    return PImp->MsgWhoKilledMe();
}
