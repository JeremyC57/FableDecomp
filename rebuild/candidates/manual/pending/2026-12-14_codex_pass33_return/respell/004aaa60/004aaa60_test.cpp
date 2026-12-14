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
unsigned long payload[4];
int calls, errors;
bool value;

CThing* FABLE_FASTCALL Observe(void* receiver, void*)
{
    if (receiver != inner) ++errors;
    ++calls;
    return value ? reinterpret_cast<CThing*>(payload) : 0;
}
}

int main()
{
    slots[11] = reinterpret_cast<void*>(&Observe);
    inner[0] = slots;
    outer[0] = slots;
    CScriptThing* object = reinterpret_cast<CScriptThing*>(outer);
    for (int i=0; i<4096; ++i) {
        bool active = (i & 1) != 0;
        value = (i & 2) != 0;
        outer[1] = active ? inner : 0;
        calls = 0;
        if (object->CScriptThing::GetPThing() != (active && value ? reinterpret_cast<CThing*>(payload) : 0)) return 1;
        if (calls != (active ? 1 : 0) || errors) return 2;
        if (outer[1] != (active ? inner : 0)) return 3;
    }
    puts("004aaa60_TEST PASS");
    return 0;
}
