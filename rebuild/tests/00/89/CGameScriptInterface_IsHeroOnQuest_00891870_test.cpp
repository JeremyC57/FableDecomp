// Behaviour test for 0x00891870: CGameScriptInterface::IsHeroOnQuest() const -- asks the one quest manager
// Its answer is the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" bool __fastcall Function(const void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsHeroOnQuest@CGameScriptInterface@@UBE_NXZ")
static long g_manager, g_self; extern "C" { void* g_pointer[2] = { &g_manager, 0 }; } static bool g_yes;
extern "C" bool __fastcall Ask(const void* self) { CHECK(self == &g_manager); Log("ask"); return g_yes; }
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_g_pointer")
#pragma comment(linker, "/alternatename:?IsBetweenQuestStartAndFinishScreensIgnoringVignettes@CQuestManager@@QBE_NXZ=@Ask@4")
int main()
{
    char* const level = Here();
    for (int k = 0; k < 4; ++k) { g_yes = (k & 1) != 0; CHECK((Dirty(), Function(&g_self)) == g_yes); EXPECT("ask "); }
    CHECK(Here() == level);
    printf(g_fails ? "00891870_TEST FAIL\n" : "CGameScriptInterface_00891870_TEST PASS\n");
    return g_fails ? 1 : 0;
}
