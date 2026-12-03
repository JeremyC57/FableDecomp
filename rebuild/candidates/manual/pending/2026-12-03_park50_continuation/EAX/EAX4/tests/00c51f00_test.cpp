// Behaviour test for 0x00C51F00 CCodaEAX::SetEAX4Source (R-WFM4-1). The test links the row object: it sees only the engine header's
// declaration (FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY, without the inline opt-in), so the self-contained link fails and the lane links
// the row's /O2 object, whose pick-any copy is the code under test. An explicit instantiation (which skips access checks) takes the
// private member's address, so the call goes to the row's own ?SetEAX4Source@CCodaEAX@@AAEHIPAXIPAUEAXSOURCE_tag@@@Z.
// CEAXBuffer::EAX4Source and CCodaEAX::ProcessChanges are instrumented stubs that log the call order.
// Checks: a null source returns -4 and calls nothing; otherwise EAX4Source runs once on the source's lpEAXBuffer with the caller's
// property, value and size and an out pointer; a 0 result hands the change list it wrote, with the source, to ProcessChanges on the
// same CCodaEAX and returns 0; a nonzero result is returned as is and skips ProcessChanges.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXBuffer.h"

typedef int (CCodaEAX::*SetEAX4SourceFn)(unsigned int, void*, unsigned int, EAXSOURCE_tag*);
static SetEAX4SourceFn g_set;
template<SetEAX4SourceFn F> struct TakeSetEAX4Source {
    TakeSetEAX4Source() { g_set = F; }
    static TakeSetEAX4Source instance;
};
template<SetEAX4SourceFn F> TakeSetEAX4Source<F> TakeSetEAX4Source<F>::instance;
template struct TakeSetEAX4Source<&CCodaEAX::SetEAX4Source>;

static char g_order[8];
static int g_n;
static CEAXBuffer* g_bufferThis;
static unsigned long g_property, g_size;
static void* g_value;
static int g_result;
static double g_changesStorage[4];
static _CHANGES* const g_changes = reinterpret_cast<_CHANGES*>(g_changesStorage);
static CCodaEAX* g_processThis;
static _CHANGES* g_processed;
static EAXSOURCE_tag* g_processedSource;

int CEAXBuffer::EAX4Source(unsigned long property, void* value, unsigned long size, _CHANGES** out)
{
    g_order[g_n++] = 'B'; g_bufferThis = this; g_property = property; g_value = value; g_size = size;
    *out = g_changes;
    return g_result;
}
void CCodaEAX::ProcessChanges(_CHANGES* changes, EAXSOURCE_tag* source)
{
    g_order[g_n++] = 'P'; g_processThis = this; g_processed = changes; g_processedSource = source;
}

static double g_eax[(sizeof(CCodaEAX) + sizeof(double) - 1) / sizeof(double)];
static double g_buffer[(sizeof(CEAXBuffer) + sizeof(double) - 1) / sizeof(double)];

static void reset(int result)
{
    memset(g_order, 0, sizeof(g_order)); g_n = 0; g_bufferThis = 0; g_property = g_size = 0; g_value = 0; g_result = result;
    g_processThis = 0; g_processed = 0; g_processedSource = 0;
}

int main()
{
    if (!g_set) { puts("00c51f00_TEST FAIL access"); return 1; }
    CCodaEAX* eax = reinterpret_cast<CCodaEAX*>(g_eax);
    EAXSOURCE_tag source;
    memset(&source, 0, sizeof(source));
    source.lpEAXBuffer = g_buffer;
    long value = -1200;

    reset(0);
    if ((eax->*g_set)(EAXSOURCE_ROOM, &value, sizeof(value), 0) != -4 || g_n != 0) { puts("00c51f00_TEST FAIL null source"); return 2; }

    reset(0);
    int r = (eax->*g_set)(EAXSOURCE_ROOM, &value, sizeof(value), &source);
    if (r != 0 || strcmp(g_order, "BP") != 0 || g_bufferThis != (CEAXBuffer*)(void*)g_buffer || g_property != EAXSOURCE_ROOM ||
        g_value != &value || g_size != sizeof(value) || g_processThis != eax || g_processed != g_changes || g_processedSource != &source) {
        puts("00c51f00_TEST FAIL success"); return 3;
    }

    reset(-3);
    r = (eax->*g_set)(EAXSOURCE_ROOM | 0x80000000u, &value, sizeof(value), &source);
    if (r != -3 || strcmp(g_order, "B") != 0 || g_property != (EAXSOURCE_ROOM | 0x80000000u)) { puts("00c51f00_TEST FAIL error"); return 4; }

    reset(5);
    r = (eax->*g_set)(EAXSOURCE_DIRECT, &value, sizeof(value), &source);
    if (r != 5 || strcmp(g_order, "B") != 0) { puts("00c51f00_TEST FAIL positive"); return 5; }
    puts("00c51f00_TEST PASS");
    return 0;
}
