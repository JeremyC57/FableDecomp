// Behaviour test for 0x00C377F0: CSoundResource::DropFinishedVoice()
// No event; events at 0.5, just before, at and behind the end, in state 0 and in another.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?DropFinishedVoice@CSoundResource@@QAEXXZ")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_sound[0x14]; static void* g_manager; static float g_position; static int g_state;
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_sound); return &g_manager; }
#pragma comment(linker, "/alternatename:?GetEventManager@CSoundResource@@QAEPAUCSoundEventManager@@XZ=@Manager@4")
extern "C" float __fastcall Position(void* self, void*, unsigned int event, int* state) { CHECK(self == &g_manager && event == 0x77); *state = g_state; Log("position"); return g_position; }
int main()
{
    g_manager = TableWith(28, (void*)Position); At<long>(g_sound, 4) = -1; Function(g_sound); EXPECT(""); CHECK(At<long>(g_sound, 4) == -1); static const float positions[4] = { 0.5f, 0.999f, 1.0f, 1.5f };
    for (int k = 0; k < 8; ++k) { g_state = k & 4 ? 2 : 0; g_position = positions[k & 3]; At<long>(g_sound, 4) = 0x77; Function(g_sound); EXPECT("position "); CHECK(At<long>(g_sound, 4) == (k == 2 || k == 3 ? -1 : 0x77)); }
    printf(g_fails ? "00c377f0_TEST FAIL\n" : "00c377f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
