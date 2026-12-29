// Behaviour test for 0x00C37770: CSoundResource::CSoundResource(registry, number)
// All five members, and the sound is complete when slot 9 of the list gets it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self, void*, void* registry, unsigned int number);
#pragma comment(linker, "/alternatename:@Function@16=??0CSoundResource@@QAE@PAVCResourceRegistry@@I@Z")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_registry[0xD4], g_sound[0x18];
static void Whole() { CHECK(At<void*>(g_sound, 0) == g_registry && At<long>(g_sound, 4) == -1 && At<long>(g_sound, 8) == 0x1234 && At<long>(g_sound, 0xc) == 0 && At<long>(g_sound, 0x10) == 0 && At<long>(g_sound, 0x14) == 0x5A5A5A5A); }
extern "C" void __fastcall Add(void* self, void*, void* sound) { CHECK(self == g_registry + 0x38 && sound == g_sound); Whole(); Log("add"); }
int main()
{
    At<void*>(g_registry, 0x38) = TableWith(9, (void*)Add); memset(g_sound, 0x5A, sizeof g_sound); CHECK(Function(g_sound, 0, g_registry, 0x1234) == g_sound); EXPECT("add "); Whole();
    printf(g_fails ? "00c37770_TEST FAIL\n" : "00c37770_TEST PASS\n");
    return g_fails ? 1 : 0;
}
