// Behaviour test for 0x0041CE6A: NUISystem::CManager::ClearErrorMessage() -- takes the flag back (+0x9C), hides the message (+0xA0), deletes it and forgets it
// A message that takes itself away while it is hidden is not deleted a second time.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ClearErrorMessage@CManager@NUISystem@@QAEXXZ")
static unsigned char g_manager[0xB0]; static void* g_table[0x40]; static void** g_messages[2] = { g_table, g_table }; static bool g_gone; static int g_which;
#define g_message g_messages[g_which]                                 // two addresses, one with and one without the bit 4
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void* __fastcall Delete(void* self, void*, unsigned int flags) { CHECK(self == &g_message && flags == 1 && g_manager[0x9C] == 0); Log("delete"); return self; }
static void __fastcall ChangeState(void* self, void*, unsigned long state) { CHECK(self == &g_message && state == 0 && g_manager[0x9C] == 0); if (g_gone) At<void*>(g_manager, 0xA0) = 0; Log("hide"); }
int main()
{
    char* const level = Here();
    int i; for (i = 0; i < 0x40; ++i) g_table[i] = (void*)Wrong; g_table[0] = (void*)Delete; g_table[0x30] = (void*)ChangeState;
    for (int k = 0; k < 4; ++k) { g_gone = k & 1; g_which = k >> 1; memset(g_manager, 0x5A, sizeof g_manager); At<void*>(g_manager, 0xA0) = &g_message; (Dirty(), Function(g_manager)); EXPECT(g_gone ? "hide " : "hide delete ");
        for (i = 0; i < 0xB0; ++i) CHECK(g_manager[i] == (i == 0x9C || (i >= 0xA0 && i < 0xA4) ? 0 : 0x5A)); }
    CHECK(Here() == level);
    printf(g_fails ? "0041ce6a_TEST FAIL\n" : "CManager_0041ce6a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
