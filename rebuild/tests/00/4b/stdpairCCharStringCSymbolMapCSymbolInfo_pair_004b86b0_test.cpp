// Behaviour test of 0x004B86B0, std::_Destroy of pair<CCharString, CRuntimeQuestPersistence::CPersistInfo>, run on the row's own object.
// Expected from the code of Fable.exe: the strings at +0x08, +0x04 and +0x00 are destroyed, in this order; nothing else of the record is touched.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static int g_fails; static char g_log[4000];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
static unsigned long g_words[5];
extern "C" void __fastcall StubString(void* p) { char s[20]; sprintf(s, "%d ", (int)((char*)p - (char*)&g_words[1])); Log(s); }
void __cdecl operator delete(void* p) { Log(p == &g_words[1] ? "free " : "free-wrong "); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StubString@4")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??$_Destroy@U?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@@std@@YIXPAU?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@0@@Z")
int main()
{
    for (unsigned int i = 0; i < 2; ++i) {
        unsigned long before[5]; memset(g_words, 0x5A + i, sizeof g_words); memcpy(before, g_words, sizeof before); g_log[0] = 0;
        setjmp(g_before); Function(&g_words[1]); setjmp(g_after); if (!Kept()) Log("registers ");
        if (strcmp(g_log, "8 4 0 ") || memcmp(before, g_words, sizeof before)) { ++g_fails; printf("run %u: %s\n", i, g_log); }
    }
    printf(g_fails ? "004b86b0_TEST FAIL\n" : "004b86b0_TEST PASS\n"); return g_fails ? 1 : 0;
}
