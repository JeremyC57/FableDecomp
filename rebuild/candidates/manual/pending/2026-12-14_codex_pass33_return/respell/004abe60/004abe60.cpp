// Leaf: ?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

CScriptThing CScriptThing::MsgWhoKilledMe() const
{
    if (PImp.IsNull())
        return *this;
    return PImp->MsgWhoKilledMe();
}
