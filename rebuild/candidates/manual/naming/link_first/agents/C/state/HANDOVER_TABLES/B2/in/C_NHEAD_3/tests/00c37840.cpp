// Behaviour test for 0x00C37840: CSoundResource::Update()
// Peak zero with and without an event; a peak without an event starts one (every word of the 80 bytes of parameters); a peak with an event sets its gain.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Update@CSoundResource@@QAEXXZ")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_sound[0x14]; static void* g_manager; static float g_position; static int g_state;
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_sound); return &g_manager; }
#pragma comment(linker, "/alternatename:?GetEventManager@CSoundResource@@QAEPAUCSoundEventManager@@XZ=@Manager@4")
static int g_over;
extern "C" void __fastcall Drop(void* self) { CHECK(self == g_sound); Log("drop"); if (g_over) At<long>(g_sound, 4) = -1; }
extern "C" void __fastcall Stop(void* self, void*, unsigned int event) { CHECK(self == &g_manager && event == 0x77); Log("stop"); }
extern "C" void __fastcall Gain(void* self, void*, unsigned int event, float gain) { CHECK(self == &g_manager && event == 0x77 && gain == 0.25f); Log("gain"); }
static char* g_params; extern "C" void* __fastcall Override(char* self) { g_params = self; for (int i = 0; i < 7; ++i) At<long>(self, 4 * i) = 0x1000 + i; return self; }
extern "C" void* __fastcall Place(char* self) { CHECK(self == g_params + 0x30); for (int i = 0; i < 4; ++i) At<long>(self, 4 * i) = 0x2000 + i; return self; }
extern "C" void __fastcall Loop(char* self, void*, long count) { CHECK(self == g_params && count == -1); At<long>(self, 0) = 0x3000; Log("loop"); }
extern "C" long __fastcall Play(void* self, void*, long sound, long flags, char* p) { CHECK(self == &g_manager && sound == 0x55 && flags == 0 && p == g_params); static const long want[20] = { 0x3000, 0x1001, 0x1002, 0x1003, 0x1004, 0x1005, 0x1006, -1, 0, 0x3E800000, 0x3F800000, 0, 0x2000, 0x2001, 0x2002, 0x2003, 0, 0, 0, 0 };
    for (int i = 0; i < 20; ++i) CHECK((i == 17 ? At<unsigned short>(p, 4 * i) : At<long>(p, 4 * i)) == want[i]); Log("play"); return 0x99; }
#pragma comment(linker, "/alternatename:?DropFinishedVoice@CSoundResource@@QAEXXZ=@Drop@4")
#pragma comment(linker, "/alternatename:??0CSoundPlayParameterOverride@@QAE@XZ=@Override@4")
#pragma comment(linker, "/alternatename:??0CSoundPosition@@QAE@XZ=@Place@4")
#pragma comment(linker, "/alternatename:?SetLoopCount@CSoundPlayParameterOverride@@QAEXH@Z=@Loop@12")
#pragma comment(linker, "/alternatename:?Play@CSoundEventManager@@QAEJJJPBUCPKVoiceParams@@@Z=@Play@20")
static void Run(long event, float peak, int over) { At<long>(g_sound, 4) = event; At<long>(g_sound, 8) = 0x55; At<float>(g_sound, 0xc) = peak; g_over = over; Function(g_sound); }
int main()
{
    TableWith(22, (void*)Stop); g_manager = TableWith(25, (void*)Gain);
    Run(-1, 0.0f, 0); EXPECT("drop "); CHECK(At<long>(g_sound, 4) == -1); Run(0x77, 0.0f, 0); EXPECT("drop stop "); CHECK(At<long>(g_sound, 4) == -1); Run(0x77, 0.0f, 1); EXPECT("drop ");
    Run(0x77, 0.25f, 0); EXPECT("drop gain "); CHECK(At<long>(g_sound, 4) == 0x77); Run(-1, 0.25f, 0); EXPECT("drop loop play "); CHECK(At<long>(g_sound, 4) == 0x99); Run(0x77, 0.25f, 1); EXPECT("drop loop play "); CHECK(At<float>(g_sound, 0xc) == 0.25f);
    printf(g_fails ? "00c37840_TEST FAIL\n" : "00c37840_TEST PASS\n");
    return g_fails ? 1 : 0;
}
