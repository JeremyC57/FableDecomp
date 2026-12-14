// Leaf: ??0CScreenFilterSThingByPass@@QAE@AAVCScriptThing@@_N@Z
// Flags: /O2 /Oy /W3 /Os
// FableWin module 15 records the inline constructor. Its argument is a non-const reference.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"

namespace {
// Fidelity: a constructor has no address-of expression. Instantiate the shared
// definition out of line so the script caller can use this exact copy.
#pragma inline_depth(0)
void ReferenceBypass(CScriptThing& source, bool bypass)
{
    CScreenFilterSThingByPass value(source, bypass);
}
#pragma inline_depth()
}
