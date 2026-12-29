// Behaviour test for 0x00D69450: NScript::CQ_HangingTreeEvilScript::OnPersist(CPersistContext&) -- hands QuestStartScreenShown to the context by name, with false as the value to start from
// Loading (the context writes both values) and saving (it only reads); the name, the place of the member, the value of the default and the context are compared, and nothing else is written.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void __fastcall Function(void* self, void*, void* context);
#pragma comment(linker, "/alternatename:@Function@12=?OnPersist@CQ_HangingTreeEvilScript@NScript@@UAEXAAVCPersistContext@@@Z")
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void*, unsigned int, unsigned long, unsigned long);
static char* g_self; static char g_old[0x100], g_context[16]; static int g_calls, g_value;                              // the object lies above 16 MB: the byte of the default value first holds the top byte of its address
class CPersistContext { public: template<class T> void Transfer(const char* name, T& value, const T& start); };
template<> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& start) { ++g_calls; CHECK((char*)this == g_context && !strcmp(name, "QuestStartScreenShown") && (char*)&value == g_self + 0x54 && *(const unsigned char*)&start == 0 && &start != &value); if (g_value >= 0) value = g_value != 0; }
int main()
{
    g_self = (char*)VirtualAlloc((void*)0x5A000000, 0x1000, 0x3000, 4); if (!g_self || !((unsigned long)g_self >> 24)) { printf("no memory above 16 MB"); return 1; }
    for (int k = 0; k < 6; ++k) {
        memset(g_self, 0x5A, sizeof g_old); g_self[0x54] = (char)(k & 1); memcpy(g_old, g_self, sizeof g_old); g_value = k / 2 - 1; g_calls = 0; g_fill = k & 1 ? 0xC1 : 0x5A;
        (FillStack(), Function)(g_self, 0, g_context); CHECK(g_calls == 1); if (g_value >= 0) g_old[0x54] = (char)g_value; CHECK(!memcmp(g_self, g_old, sizeof g_old));
    }
    printf(g_fails ? "00d69450_TEST FAIL\n" : "00d69450_TEST PASS\n");
    return g_fails ? 1 : 0;
}
