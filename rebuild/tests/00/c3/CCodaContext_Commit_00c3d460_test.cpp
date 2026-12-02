#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_SOUND_POSITION_WRAPPERS
#ifndef _MSC_VER
#define __cdecl
#define __stdcall
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#include "engine/CCodaContext.h"
CCodaObjectBase::~CCodaObjectBase() {}
extern "C" void __cdecl CodaFree(void* p) { free(p); }
CCodaContext CODA;

int main() {
    CCodaContext context;
    for (unsigned int i = 0; i < 256; ++i) {
        unsigned int flags = i * 0x01010101u;
        unsigned char before[sizeof(context)];
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&context);
        assert(sizeof(context) == 0xa8);
        memcpy(bytes+0xa4, &flags, sizeof(flags));
        memcpy(before, bytes, sizeof(context));
        flags |= 0x80000000u;
        memcpy(before+0xa4, &flags, sizeof(flags));
        context.Commit(); assert(!memcmp(before, bytes, sizeof(context)));
        context.Commit(); assert(!memcmp(before, bytes, sizeof(context)));
    }
    puts("00c3d460_TEST PASS"); return 0;
}
