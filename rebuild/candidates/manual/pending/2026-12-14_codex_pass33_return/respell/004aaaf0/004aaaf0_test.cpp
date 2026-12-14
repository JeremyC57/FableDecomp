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
unsigned long name[sizeof(CCharString)];
int calls, errors;
bool value;

bool FABLE_FASTCALL Observe(void* receiver, void*, const CCharString& passed)
{
    if (receiver != inner || &passed != reinterpret_cast<CCharString*>(name)) ++errors;
    ++calls;
    return value;
}
}

int main()
{
    slots[18] = reinterpret_cast<void*>(&Observe);
    inner[0] = slots;
    outer[0] = slots;
    CScriptThing* object = reinterpret_cast<CScriptThing*>(outer);
    for (int i=0; i<4096; ++i) {
        bool active = (i & 1) != 0;
        value = (i & 2) != 0;
        outer[1] = active ? inner : 0;
        calls = 0;
        if (object->CScriptThing::MsgIsKilledBy(*reinterpret_cast<CCharString*>(name)) != (active && value)) return 1;
        if (calls != (active ? 1 : 0) || errors) return 2;
        if (outer[1] != (active ? inner : 0)) return 3;
    }
    puts("004aaaf0_TEST PASS");
    return 0;
}
