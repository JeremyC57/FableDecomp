// Behaviour test for CGameDefinitionManager::Set 0x0044C71F: Set forwards its argument to PClass.Reset (the out-of-line
// CCountedPointer<CGameDefinitionManager>::Reset 0x00450142), on the static PClass every time.
#include <cstdio>
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"

static int g_calls = 0;
static void* g_lastThis = 0;
static CGameDefinitionManager* g_lastArg = 0;
template<> void CCountedPointer<CGameDefinitionManager>::Reset(CGameDefinitionManager* data)
{
    ++g_calls; g_lastThis = this; g_lastArg = data; Data = data;
}
struct CTestAccess : CGameDefinitionManager {
    static void* PClassAddress() { return &PClass; }
};
CCountedPointer<CGameDefinitionManager> CGameDefinitionManager::PClass;

int main()
{
    CCountedPointer<CGameDefinitionManager> local;   // VC7.1 emits the test's Reset specialization only where it is called
    local.Reset(0);
    g_calls = 0; g_lastThis = 0;
    CGameDefinitionManager* fake = (CGameDefinitionManager*)0x1234;
    CGameDefinitionManager::Set(fake);
    if (g_calls != 1 || g_lastArg != fake) { std::printf("FAIL arg\n"); return 1; }
    if (g_lastThis != CTestAccess::PClassAddress()) { std::printf("FAIL this\n"); return 1; }
    CGameDefinitionManager::Set(0);
    if (g_calls != 2 || g_lastArg != 0 || g_lastThis != CTestAccess::PClassAddress()) { std::printf("FAIL null\n"); return 1; }
    std::printf("_global_0044c71f_TEST PASS\n");
    return 0;
}
