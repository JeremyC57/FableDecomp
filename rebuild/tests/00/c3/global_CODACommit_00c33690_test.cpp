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

static unsigned int calls;
void CCodaContext::Commit() { assert(this == &CODA); ++calls; }
extern "C" void __stdcall CODA_Commit();
int main() {
    for (unsigned int i = 0; i < 257; ++i) { CODA_Commit(); assert(calls == i + 1); }
    puts("00c33690_TEST PASS"); return 0;
}
