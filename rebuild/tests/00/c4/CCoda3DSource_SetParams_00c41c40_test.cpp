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
    assert(sizeof(source) == 476 && sizeof(_C3DSOURCE) == 76);
    // Input record order differs from the retail object's scalar member order.
    const int fields[] = {344,356,368,400,404,408,384,388,380,392,396,412,416};
    const int inputs[] = {0,12,24,36,40,44,48,52,56,60,64,68,72};
    const unsigned int dirty[] = {0x8000,0x10000,0x80000,0x100000,0x100000,0x200000,
        0x40000,0x40000,0x40000,0x40000,0x10000,0x400000,0x400000};
    for (unsigned int mask=0; mask < 8192; ++mask) {
        _C3DSOURCE params = {0};
        unsigned char expected[sizeof(source)];
        unsigned int initial = 1u << (mask % 32), flags = initial;
        memcpy(bytes+472, &initial, 4);
        for (int i=0; i<13; ++i) {
            int width = i < 3 ? 12 : 4;
            unsigned char* input = reinterpret_cast<unsigned char*>(&params)+inputs[i];
            for (int k=0; k<width; k+=4) {
                float value = float(i+1) + 0.25f*k;
                memcpy(input+k, &value, 4);
            }
            memcpy(bytes+fields[i], input, width);
            if (mask & (1u<<i)) {
                memset(bytes+fields[i], 0, width);
                flags |= dirty[i];
            }
        }
        memcpy(expected, bytes, sizeof(source));
        for (int j=0; j<13; ++j)
            memcpy(expected + fields[j], reinterpret_cast<unsigned char*>(&params)+inputs[j], j<3?12:4);
        memcpy(expected+472, &flags, 4);
        source.SetParams(params);
        assert(!memcmp(bytes, expected, sizeof(source)));
    }
    puts("00c41c40_TEST PASS"); return 0;
}
