// Leaf: ?SetAsUsable@CScriptThing@@UAEX_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

void CScriptThing::SetAsUsable(bool usable)
{
    CScriptThing* imp = PImp.Data;
    if (imp)
        imp->SetAsUsable(usable);
}
