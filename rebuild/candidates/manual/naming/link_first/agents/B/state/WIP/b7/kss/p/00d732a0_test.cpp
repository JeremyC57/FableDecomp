// Behaviour test for 0x00D732A0 NScript::CQ_HangingTreeGoodScript::CHTG_Executioner::OnPredicateFail: assigns "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED"
// (retail 0x012D29D4) to the script's ReasonForFailing (+0x9C), then sets MissionFailed (+0x4B).
// Linked behaviour test (NF418, 2026-11-25): the row function is declared by the shared header, not defined here, so the test links the row object; the callee
// CCharString::operator=(const char*) is defined below and asserts the literal text the row passes (a mutated literal fails). The function is private: the test
// is let in as a friend at each access label of the header, which leaves the member's access, and so its symbol, as it is.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS
struct TestAccess;
#define private friend struct TestAccess; private
#include "engine/CQ_HangingTreeGoodScript.h"
#undef private
static union { double align; unsigned char bytes[0x100]; } g_script, g_entity;
static const void* g_this = 0; static const char* g_s = 0; static int g_calls = 0, g_flagAtCall = -1;
const CCharString& CCharString::operator=(const char* text) { g_this = this; g_s = text; ++g_calls; g_flagAtCall = g_script.bytes[0x4b]; return *this; }
struct TestAccess {
    typedef NScript::CQ_HangingTreeGoodScript::CHTG_Executioner Executioner;
    static void Run()
    {
        Executioner* entity = (Executioner*)g_entity.bytes;
        entity->ParentClass = (NScript::CQ_HangingTreeGoodScript*)g_script.bytes;
        entity->Executioner::OnPredicateFail();
    }
};
int main()
{
    unsigned char expected[0x100];
    std::memset(g_script.bytes, 0, sizeof(g_script.bytes));
    std::memset(expected, 0, sizeof(expected));
    expected[0x4b] = 1;
    TestAccess::Run();
    if (*(void**)(g_entity.bytes + 0x14) == (void*)g_script.bytes && g_calls == 1 && g_this == (void*)(g_script.bytes + 0x9c) && g_flagAtCall == 0
        && std::memcmp(g_script.bytes, expected, sizeof(expected)) == 0 && g_s != 0 && std::strcmp(g_s, "TEXT_QST_030_FAILURE_EXECUTIONER_KILLED") == 0) {
        std::printf("PARITY_OK\n"); return 0; }
    std::printf("FAIL calls=%d flag=%d s=%s\n", g_calls, g_script.bytes[0x4b], g_s ? g_s : "(null)");
    return 1;
}
