#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/EAIStateGroupType.h"
#include <stdio.h>

namespace {
void* inner[3];
int calls, errors;
EAIStateGroupType value;

EAIStateGroupType FABLE_FASTCALL Probe(void* receiver, void*)
{
    if (receiver!=inner) ++errors;
    ++calls;
    return value;
}
}

int main()
{
    void* slots[79] = {0};
    slots[13] = reinterpret_cast<void*>(&Probe);
    inner[0] = slots;
    void* outer[3] = {0};
    const CScriptThing* subject = reinterpret_cast<CScriptThing*>(outer);
    for (unsigned i=0; i<4096; ++i) {
        bool active = (i&1)!=0;
        value = (i&2) ? AI_STATE_FOLLOWING : AI_STATE_NONE;
        outer[1] = active ? inner : 0;
        calls = 0;
        if (subject->CScriptThing::GetCurrentStateGroupType() != (active ? value : AI_STATE_NONE)) return 1;
        if (errors || calls!=(active?1:0)) return 2;
    }
    puts("004aaa90_TEST PASS");
    return 0;
}
