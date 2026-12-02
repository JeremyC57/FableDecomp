// Test for 0x00800D30 CPersistContext::Transfer<C2DVector>(name, value): it must forward the same name and value with a (0, 0)
// default C2DVector to the three-argument Transfer<C2DVector> (0x00800B90, stubbed here to record its arguments).
// wfr3 C28 (2026-12-02): rewritten on the shared engine/CPersistContext.h + engine/C2DVector.h (was a standalone host copy of the
//   row-local model); links the row object.
#include <stdio.h>
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_C2DVECTOR
#include "engine/CPersistContext.h"
#include "engine/C2DVector.h"

static const char* g_name;
static C2DVector* g_value;
static float g_dx = 1.0f, g_dy = 1.0f;
static int g_calls;

template<> void CPersistContext::Transfer<C2DVector>(const char* name, C2DVector& value, const C2DVector& defaultValue)
{
    ++g_calls; g_name = name; g_value = &value; g_dx = defaultValue.X; g_dy = defaultValue.Y;
}

int main()
{
    static unsigned char storage[64];
    CPersistContext* ctx = reinterpret_cast<CPersistContext*>(storage);
    C2DVector v(3.0f, 4.0f);
    const char* nm = "Offset";
    ctx->Transfer(nm, v);   // the row (0x00800D30): the primary template is declaration-only here
    if (g_calls == 1 && g_name == nm && g_value == &v && g_dx == 0.0f && g_dy == 0.0f && v.X == 3.0f) {
        printf("00800d30_TEST PASS\n");
        return 0;
    }
    printf("00800d30_TEST FAIL calls=%d\n", g_calls);
    return 1;
}
