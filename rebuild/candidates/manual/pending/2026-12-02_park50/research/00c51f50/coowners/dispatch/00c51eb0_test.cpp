#include <cassert>
#include "rebuild_abi.h"
#include <cstdio>
#include <cstdlib>
#ifndef _MSC_VER
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

typedef int (CCodaEAX::*SlotMethod)(unsigned int, unsigned int, void*, unsigned int, EAXSOURCE_tag*);
static SlotMethod setter;
static CEAXListener listener;
static unsigned expectedSlot, expectedProperty, expectedSize, steps;
static void* expectedData;
static EAXSOURCE_tag* expectedSource;
static _CHANGES changes;
static bool fill;
static int status;
CCodaObjectBase::~CCodaObjectBase() {}
CEAXListener::~CEAXListener() {}
extern "C" void FABLE_CDECL CodaFree(void* block) { std::free(block); }
int CCodaEAX::Create() {
    m_pEAXListener = &listener;
    setter = &CCodaEAX::SetEAX4FXSlot;
    return 0;
}
int CEAXListener::EAX4FXSlot(unsigned long slot, unsigned long property, void* data,
                            unsigned long size, _CHANGES** result) {
    assert(steps++ == 0 && this == &listener && *result == 0);
    assert(slot == expectedSlot && property == expectedProperty && data == expectedData && size == expectedSize);
    if (fill) *result = &changes;
    return status;
}
void CCodaEAX::ProcessChanges(_CHANGES* result, EAXSOURCE_tag* source) {
    assert(steps++ == 1 && result == (fill ? &changes : 0) && source == expectedSource);
}
int main() {
    CCodaEAX manager;
    EAXSOURCE_tag src = {};
    int payload = 0;
    manager.Create();
    unsigned count = 0;
    for (unsigned slot = 0; slot < 6; ++slot)
        for (unsigned property = 0; property < 32; ++property)
            for (int mode = 0; mode < 16; ++mode)
                for (int result = -5; result < 3; ++result) {
                    expectedSlot = slot;
                    expectedProperty = property | (mode & 1 ? 0x80000000u : 0);
                    expectedData = mode & 2 ? &payload : 0;
                    expectedSource = mode & 4 ? &src : 0;
                    expectedSize = property * 4;
                    fill = (mode & 8) != 0;
                    status = result;
                    steps = 0;
                    assert((manager.*setter)(slot, expectedProperty, expectedData, expectedSize, expectedSource) == result);
                    assert(steps == 2);
                    ++count;
                }
    std::printf("00c51eb0_TEST PASS %u\n", count);
    return 0;
}
