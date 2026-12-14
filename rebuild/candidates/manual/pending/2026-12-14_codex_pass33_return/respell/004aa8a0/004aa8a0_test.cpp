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
struct Access : CScriptThing {
    bool equal(const CScriptThing& other) const
    {
        return CScriptThing::IsEqualTo(other);
    }
};
}
int main()
{
    unsigned long buffer[6];
    for (int i=0; i<4096; ++i) {
        memset(buffer, i & 255, sizeof(buffer));
        const Access* left = reinterpret_cast<const Access*>(buffer);
        const Access* right = reinterpret_cast<const Access*>(buffer+3);
        if (left->equal(*left) || left->equal(*right)) return 1;
    }
    puts("004aa8a0_TEST PASS");
    return 0;
}
