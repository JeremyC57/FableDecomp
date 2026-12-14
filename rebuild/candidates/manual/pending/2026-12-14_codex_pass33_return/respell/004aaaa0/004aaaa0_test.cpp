#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#include <stdio.h>

namespace {
void* inner[3];
int calls, errors;
EScriptAIPriority value;

EScriptAIPriority FABLE_FASTCALL Probe(void* receiver, void*)
{
    if (receiver!=inner) ++errors;
    ++calls;
    return value;
}
}

int main()
{
    void* slots[79] = {0};
    slots[14] = reinterpret_cast<void*>(&Probe);
    inner[0] = slots;
    void* outer[3] = {0};
    const CScriptThing* subject = reinterpret_cast<CScriptThing*>(outer);
    for (unsigned i=0; i<4096; ++i) {
        bool active = (i&1)!=0;
        value = (i&2) ? SCRIPT_AI_PRIORITY_HIGHEST : SCRIPT_AI_PRIORITY_LOWEST;
        outer[1] = active ? inner : 0;
        calls = 0;
        if (subject->CScriptThing::GetCurrentScriptPriority() != (active ? value : SCRIPT_AI_PRIORITY_LOWEST)) return 1;
        if (errors || calls!=(active?1:0)) return 2;
    }
    puts("004aaaa0_TEST PASS");
    return 0;
}
