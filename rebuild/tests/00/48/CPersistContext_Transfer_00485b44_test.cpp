// Test for 0x00485B44 CPersistContext::Transfer<C3DVector>(name, value): it must forward the same name and value with a (0, 0, 0)
// default C3DVector to the three-argument Transfer<C3DVector> (0x004859AD, stubbed here to record its arguments).
// wfr3 C28 (2026-12-02): rewritten on the shared engine/CPersistContext.h + engine/C3DVector.h (was a standalone host copy of the
//   row-local model); links the row object.
#include <stdio.h>
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"
#include "engine/C3DVector.h"

static const char* g_name;
static C3DVector* g_value;
static float g_d[3] = { 1.0f, 1.0f, 1.0f };
static int g_calls;

template<> void CPersistContext::Transfer<C3DVector>(const char* name, C3DVector& value, const C3DVector& defaultValue)
{
    ++g_calls; g_name = name; g_value = &value; g_d[0] = defaultValue.X; g_d[1] = defaultValue.Y; g_d[2] = defaultValue.Z;
}

int main()
{
    static unsigned char storage[64];
    CPersistContext* ctx = reinterpret_cast<CPersistContext*>(storage);
    C3DVector v(1.0f, 2.0f, 3.0f);
    const char* nm = "Position";
    ctx->Transfer(nm, v);   // the row (0x00485B44): the primary template is declaration-only here
    if (g_calls == 1 && g_name == nm && g_value == &v && g_d[0] == 0.0f && g_d[1] == 0.0f && g_d[2] == 0.0f && v.Z == 3.0f) {
        printf("00485b44_TEST PASS\n");
        return 0;
    }
    printf("00485b44_TEST FAIL calls=%d\n", g_calls);
    return 1;
}
