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
#include "engine/CCoda3DSource.h"
CCodaObjectBase::~CCodaObjectBase() {}
extern "C" void __cdecl CodaFree(void* p) { free(p); }

CCodaObject::~CCodaObject() {}
CCodaSource::~CCodaSource() {}
CCoda3DSource::~CCoda3DSource() {}
bool CCodaSource::Is3D() const { return false; }
bool CCoda3DSource::Is3D() const { return true; }
bool CCoda3DSource::Create(unsigned int) { abort(); return false; }
bool CCodaSource::Create(unsigned int) { abort(); return false; }
bool CCodaSource::IsCreated() const { abort(); return false; }
void CCodaSource::Release() { abort(); }

int main() {
    CCoda3DSource source;
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&source);
    assert(sizeof(source) == 476);
    for (unsigned int mask = 0; mask < 8; ++mask) {
        for (unsigned int bit = 0; bit < 32; ++bit) {
            CCodaVector start(1.0f, -2.0f, 3.0f), end(start);
            if (mask & 1) end.x = 0.0f;
            if (mask & 2) end.y = 4.5f;
            if (mask & 4) end.z = -8.0f;
            unsigned int flags = 1u << bit;
            memcpy(bytes+368, &start, 12); memcpy(bytes+472, &flags, 4);
            unsigned char before[sizeof(source)]; memcpy(before, bytes, sizeof(source));
            if (mask) flags |= 0x80000u;
            memcpy(before+368, &end, 12); memcpy(before+472, &flags, 4);
            source.SetConeDirection(end); assert(!memcmp(before, bytes, sizeof(source)));
        }
    }
    puts("00c413e0_TEST PASS"); return 0;
}
