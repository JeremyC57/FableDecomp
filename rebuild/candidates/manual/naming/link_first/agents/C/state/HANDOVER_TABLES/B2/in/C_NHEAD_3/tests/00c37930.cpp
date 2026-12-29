// Behaviour test for 0x00C37930: CSoundResource::~CSoundResource()
// With and without a playing event; with one that has just played out; the sound leaves the list last.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CSoundResource@@QAE@XZ")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_sound[0x14]; static void* g_manager; static float g_position; static int g_state;
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_sound); return &g_manager; }
#pragma comment(linker, "/alternatename:?GetEventManager@CSoundResource@@QAEPAUCSoundEventManager@@XZ=@Manager@4")
static char g_registry[0xD4]; static int g_over; static void* g_list[40];
extern "C" void __fastcall Drop(void* self) { CHECK(self == g_sound); Log("drop"); if (g_over) At<long>(g_sound, 4) = -1; }
extern "C" void __fastcall Stop(void* self, void*, unsigned int event) { CHECK(self == &g_manager && event == 0x77); Log("stop"); }
extern "C" void __fastcall Remove(void* self, void*, void* sound) { CHECK(self == g_registry + 0x38 && sound == g_sound && At<long>(g_sound, 4) == -1); Log("remove"); }
#pragma comment(linker, "/alternatename:?DropFinishedVoice@CSoundResource@@QAEXXZ=@Drop@4")
int main()
{
    g_manager = TableWith(22, (void*)Stop); for (int i = 0; i < 40; ++i) g_list[i] = (void*)Wrong; g_list[8] = (void*)Remove; At<void*>(g_registry, 0x38) = g_list; At<void*>(g_sound, 0) = g_registry;
    At<long>(g_sound, 4) = -1; Function(g_sound); EXPECT("drop remove "); At<long>(g_sound, 4) = 0x77; Function(g_sound); EXPECT("drop stop remove "); g_over = 1; At<long>(g_sound, 4) = 0x77; Function(g_sound); EXPECT("drop remove ");
    printf(g_fails ? "00c37930_TEST FAIL\n" : "00c37930_TEST PASS\n");
    return g_fails ? 1 : 0;
}
