//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   19 dummy virtuals so the real one lands at vtable offset 0x4c (0x13*4)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004abe60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
