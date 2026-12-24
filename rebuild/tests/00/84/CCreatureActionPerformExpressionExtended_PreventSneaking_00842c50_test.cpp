// Behaviour test for 0x00842C50 CCreatureAction_PerformExpressionExtended::PreventSneaking: PExpressionDef->ScriptName != "Expression_Picklock" (retail 0x0125EAC8); the ScriptName stands at +0x78 of the def, the def pointer at +0xa8.
// NF418 (2026-11-25): linked behaviour test: the row function is declared here, not defined, so the test links the row object and the
// callees below are defined under the row's spellings; it asserts the literal text the row passes (a mutated literal fails).
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureAction_PerformExpressionExtended.h"
#include "engine/CExpressionDef.h"
#include <cstdio>
#include <cstring>
static void* g_dst = 0; static const char* g_name = 0; static int g_calls = 0;
bool CDefString::operator!=(const char *name) const { g_dst = (void*)this; g_name = name; ++g_calls; return true; }
static char g_obj[0x400]; static char g_holder[0x100];
int main()
{
    CCreatureAction_PerformExpressionExtended* o = (CCreatureAction_PerformExpressionExtended*)g_obj;
    *(void**)(g_obj + 0xa8) = g_holder;
    o->CCreatureAction_PerformExpressionExtended::PreventSneaking();
    if (g_calls != 1 || g_dst != (void*)(g_holder + 0x78) || g_name == 0 || std::strcmp(g_name, "Expression_Picklock") != 0) { std::printf("BAD\n"); return 1; }
    std::printf("EXPR842C50_OK\n"); return 0;
}
