// Behaviour test of 0x00C54170: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBENGINE_COMMIT
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETTERS
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CHLRVBPARAMS_SETPAN_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#define FABLE_RETAIL_CSALBASEREVERB_CTOR
#include "rebuild_abi.h"
#include "engine/CSalSwReverb.h"
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static unsigned char* Raw(void* p, int offset) { return (unsigned char*)p + offset; }
static void* g_destroyed = 0;
void CFloatReverbDspEngine::Destroy() { g_destroyed = this; }
int main()
{
    static double block[0x900 / 8];
    memset(block, 0xAB, sizeof(block));
    ((CSalSwReverb*)block)->CSalSwReverb::Release();
    CHECK(g_destroyed == Raw(block, 0x2f8 + 0x28c));
    for (int i = 0; i < 0x824; ++i) CHECK(*Raw(block, i) == (i == 4 ? 0 : 0xAB));  // m_bActive alone
    if (g_fail) return 1;
    printf("CA_c54170_OK\n");
    return 0;
}
