#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _MSC_VER
#define __cdecl
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXBuffer.h"

typedef int (CCodaEAX::*SetSourceProperty)(unsigned int, void*, unsigned int, EAXSOURCE_tag*);
static SetSourceProperty setSourceProperty;

// The fixture supplies the SDK initialization entry point so it can take the real private member's address.
int CCodaEAX::Create()
{
    setSourceProperty = &CCodaEAX::SetEAX4Source;
    return 0;
}

static int failed;
#define CHECK(expr) do { if (!(expr)) { printf("line %d: %s\n", __LINE__, #expr); ++failed; } } while (0)

static unsigned int calls, commits;
static unsigned int expectedProperty, expectedSize;
static void* expectedValue;
static EAXSOURCE_tag* expectedSource;
static CCodaEAX* expectedManager;
static int bufferResult;
static _CHANGES changes;
CCodaObjectBase::~CCodaObjectBase() {}
CEAXBuffer::~CEAXBuffer() {}
extern "C" void __cdecl CodaFree(void* p) { free(p); }

int CEAXBuffer::EAX4Source(unsigned long property, void* value, unsigned long size, _CHANGES** out)
{
    CHECK(this == expectedSource->lpEAXBuffer);
    CHECK(property == expectedProperty && value == expectedValue && size == expectedSize);
    ++calls;
    *out = &changes;
    return bufferResult;
}

void CCodaEAX::ProcessChanges(_CHANGES* result, EAXSOURCE_tag* source)
{
    CHECK(this == expectedManager && source == expectedSource && result == &changes);
    ++commits;
}


int main()
{
    CCodaEAX manager;
    CEAXBuffer buffer;
    EAXSOURCE_tag source = {};
    source.lpEAXBuffer = &buffer;
    manager.Create();
    expectedSource = &source;
    expectedManager = &manager;
    unsigned char values[7] = {};
    for (unsigned int p = 0; p != 40; ++p) {
        for (unsigned int n = 0; n != sizeof(values); ++n) {
            expectedProperty = p;
            expectedValue = n ? &values[n] : 0;
            expectedSize = n;
            for (int result = -4; result <= 4; ++result) {
                calls = commits = 0;
                bufferResult = result;
                CHECK((manager.*setSourceProperty)(p, expectedValue, n, 0) == -4);
                CHECK(calls == 0 && commits == 0);
                CHECK((manager.*setSourceProperty)(p, expectedValue, n, &source) == result);
                CHECK(calls == 1 && commits == static_cast<unsigned int>(result == 0));
            }
        }
    }
    if (failed) return 1;
    puts("00c51f00_TEST PASS");
    return 0;
}
