#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#include "fable_compiler.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

namespace {
void* slots[79];
void* outer[3];
void* inner[3];
int calls, errors;
bool value;

void FABLE_FASTCALL Observe(void* receiver, void*, bool flag)
{
    if (receiver != inner || flag != value) ++errors;
    ++calls;
}
}

int main()
{
    slots[70] = reinterpret_cast<void*>(&Observe);
    inner[0] = slots;
    outer[0] = slots;
    CScriptThing* object = reinterpret_cast<CScriptThing*>(outer);
    for (int i=0; i<4096; ++i) {
        bool active = (i & 1) != 0;
        value = (i & 2) != 0;
        outer[1] = active ? inner : 0;
        calls = 0;
        object->CScriptThing::SetToKillOnLevelUnload(value);
        if (calls != (active ? 1 : 0) || errors) return 2;
        if (outer[1] != (active ? inner : 0)) return 3;
    }
    puts("004ab0c0_TEST PASS");
    return 0;
}
