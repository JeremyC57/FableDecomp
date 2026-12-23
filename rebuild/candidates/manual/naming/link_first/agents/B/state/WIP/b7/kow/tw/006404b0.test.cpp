#include <cstdio>
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_CENGINEMANAGER_REMOVEENGINE
#include "engine/CEngineManager.h"

static void* g_self;
static CIEngine* g_val;

void std::list<CIEngine*>::remove(CIEngine* const& val)
{
    g_self = this;
    g_val  = val;
}

int main()
{
    unsigned char obj[64];
    for (int i = 0; i < 64; ++i) obj[i] = 0x11;
    CIEngine& engine = *(CIEngine*)12345;
    ((CEngineManager*)obj)->RemoveEngine(engine);

    bool ok = (g_self == obj + 4) && (g_val == &engine);
    for (int j = 0; j < 64; ++j) if (obj[j] != 0x11) ok = false;
    if (ok) printf("006404b0_TEST PASS\n");
    else    printf("FAIL self=%p val=%p\n", g_self, (void*)g_val);
    return 0;
}
