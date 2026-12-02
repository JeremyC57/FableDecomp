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

static CCoda3DSource* expected;
static CVECTOR coordinates;
static unsigned int calls;
void CCoda3DSource::SetPosition(const CCodaVector& p) {
    assert(this == expected && !memcmp(&p, &coordinates, sizeof(coordinates))); ++calls;
}
extern "C" void __stdcall CODA_3DSourceSetPosition(void*, const CVECTOR*);
int main() {
    CCoda3DSource source; expected = &source;
    for (int i = -64; i <= 64; ++i) {
        coordinates.x = i * 7.0f; coordinates.y = (i*i + 3) * -0.25f; coordinates.z = i * 0.125f;
        CODA_3DSourceSetPosition(&source, &coordinates);
        assert(calls == static_cast<unsigned int>(i + 65));
    }
    puts("00c33fd0_TEST PASS"); return 0;
}
