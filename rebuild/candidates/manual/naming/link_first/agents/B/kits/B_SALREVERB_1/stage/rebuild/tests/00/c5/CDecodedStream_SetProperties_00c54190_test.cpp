// Behaviour test of 0x00C54190: links with the row's object, the callees are supplied here.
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
static void* g_params = 0; static int g_ids[40]; static float g_values[40]; static int g_n = 0;
static void Hit(void* self, int id, float value) { g_params = self; if (g_n < 40) { g_ids[g_n] = id; g_values[g_n] = value; } ++g_n; }
void CHLRvbParams::SetDecayTime(float v) { Hit(this, 0x10, v); }
void CHLRvbParams::SetDecayLFRatio(float v) { Hit(this, 0x14, v); }
void CHLRvbParams::SetDecayHFRatio(float v) { Hit(this, 0x18, v); }
void CHLRvbParams::SetLFReference(float v) { Hit(this, 0x1c, v); }
void CHLRvbParams::SetHFReference(float v) { Hit(this, 0x20, v); }
void CHLRvbParams::SetReflectionsGain(float v) { Hit(this, 0x24, v); }
void CHLRvbParams::SetReflectionsDelay(float v) { Hit(this, 0x28, v); }
void CHLRvbParams::SetReverbGain(float v) { Hit(this, 0x2c, v); }
void CHLRvbParams::SetReverbDelay(float v) { Hit(this, 0x30, v); }
void CHLRvbParams::SetDiffusion(float v) { Hit(this, 0x34, v); }
void CHLRvbParams::SetDensity(float v) { Hit(this, 0x38, v); }
void CHLRvbParams::SetEchoTime(float v) { Hit(this, 0x3c, v); }
void CHLRvbParams::SetEchoDepth(float v) { Hit(this, 0x40, v); }
void CHLRvbParams::SetModulationTime(float v) { Hit(this, 0x44, v); }
void CHLRvbParams::SetModulationDepth(float v) { Hit(this, 0x48, v); }
void CHLRvbParams::SetSize(float v) { Hit(this, 0x64, v); }
static int g_order = 0; static const void* g_pan1 = 0; static const void* g_pan2 = 0; static int g_commits = 0;
void CSalSwReverb::SetReflectionsPan(const CVECTOR* p) { CHECK(++g_order == 1); g_pan1 = p; }
void CSalSwReverb::SetReverbPan(const CVECTOR* p) { CHECK(++g_order == 2); g_pan2 = p; }
float __cdecl MillibelsToAmplitude_00c53b60(long mb) { return (float)mb * 2.0f; }
void CFloatReverbEngine::Commit(CHLRvbParams* p, bool bInitialise) { CHECK(p == g_params && !bInitialise); ++g_commits; }
int main()
{
    static double block[0x900 / 8]; static double environment[0x80 / 8]; int i;
    CSalSwReverb* r = (CSalSwReverb*)block; CENVIRONMENT* e = (CENVIRONMENT*)Raw(environment, 0xc);
    CENVIRONMENT* own = (CENVIRONMENT*)Raw(block, 0x224); unsigned int* flags = (unsigned int*)Raw(block, 0x290);
    memset(block, 0, sizeof(block)); memset(environment, 0, sizeof(environment));
    e->iLevel = -10000;
    r->CSalSwReverb::Update((const CCodaEnvironment*)environment);
    CHECK(*Raw(block, 4) == 0 && g_pan1 == &e->vReflectionsPan && g_pan2 == &e->vReverbPan && g_commits == 1);
    CHECK(own->iLevel == -10000 && *(int*)Raw(block, 0x294) == -10000 && *flags == 0x20 && g_n == 1 && g_ids[0] == 0x20 && g_params == Raw(block, 0x290));
    // every parameter changes: the order of the setters and the values they get
    e->iLevel = -9999; e->iLevelHF = -2; e->iLevelLF = -3; e->fDecayTime = 1.5f; e->fDecayHFRatio = 2.5f; e->fDecayLFRatio = 3.5f; e->iReflections = 4;
    e->fReflectionsDelay = 5.5f; e->iReverb = 6; e->fReverbDelay = 7.5f; e->fSize = 8.5f; e->fDiffusion = 9.5f; e->fDensity = 10.5f; e->fEchoTime = 11.5f;
    e->fEchoDepth = 12.5f; e->fModulationTime = 13.5f; e->fModulationDepth = 14.5f; e->uiHFReference = 0x80000000u; e->uiLFReference = 16;
    static const int ids[16] = { 0x10, 0x18, 0x14, 0x24, 0x28, 0x2c, 0x30, 0x64, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x1c, 0x20 };
    static const float values[16] = { 1.5f, 2.5f, 3.5f, 8.0f, 5.5f, 12.0f, 7.5f, 8.5f, 9.5f, 10.5f, 11.5f, 12.5f, 13.5f, 14.5f, 16.0f, 2147483648.0f };
    *flags = 0; g_n = 0; g_order = 0;
    r->CSalSwReverb::Update((const CCodaEnvironment*)environment);
    CHECK(*Raw(block, 4) == 1 && *flags == (0x20 | 0x40 | 0x80) && g_n == 16 && g_commits == 2);
    CHECK(*(int*)Raw(block, 0x294) == -9999 && *(int*)Raw(block, 0x298) == -3 && *(int*)Raw(block, 0x29c) == -2);
    for (i = 0; i < 16; ++i) CHECK(g_ids[i] == ids[i] && g_values[i] == values[i]);
    // no change: only the high frequency reference is set again
    *flags = 0; g_n = 0; g_order = 0;
    r->CSalSwReverb::Update((const CCodaEnvironment*)environment);
    CHECK(*flags == 0 && g_n == 1 && g_ids[0] == 0x20 && g_commits == 3);
    if (g_fail) return 1;
    printf("00c54190_TEST PASS\n");
    return 0;
}
