// Behaviour test for 0x00778DE0: CTCDNavigationSeed::Create(def_index, position) -- creates a thing for player 4 on the map under the position and places its navigation seed there
// It links the row's own object. Expected from the code of Fable.exe: the map number of the position, the thing, then by bit 88 of its components either Construct and the
// activation or Kill(false); the thing is the result only when it was activated. The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(long def_index, const float* position);
#pragma comment(linker, "/alternatename:@Function@8=?Create@CTCDNavigationSeed@@SIPAVCThing@@JABVC3DVector@@@Z")
static float g_position[3] = { 1.5f, -2.25f, 300.0f }; static char g_thing[0x80], g_driver[0x10]; static bool g_made, g_activate; static long g_map;
static void* g_world[1]; static char g_manager[0x40];
extern "C" void* g_currentManager; void* g_currentManager = g_manager;                  // CThing::PCurrentThingManager
#pragma comment(linker, "/alternatename:?PCurrentThingManager@CThing@@0PAVCThingManager@@A=_g_currentManager")
static void __fastcall Wrong(void*) { CHECK(false); }
static long __fastcall GetMapNumberAt(void* map, void*, const float* position) { Log("map"); CHECK(map == g_world && position == g_position); return g_map; }
static void* g_worldTable[32];
extern "C" void* __fastcall MakeThing(long def_index, long player, long map, bool level_persistent)
{
    Log("create"); CHECK(def_index == 77 && player == 4 && map == g_map && level_persistent); return g_made ? g_thing : 0;
}
#pragma comment(linker, "/alternatename:?Create@CThing@@SIPAV1@JJJ_N@Z=@MakeThing@16")
extern "C" void __fastcall Construct(void* seed, void*, const float* position) { Log("construct"); CHECK(seed == g_driver && position == g_position); }
#pragma comment(linker, "/alternatename:?Construct@CTCDNavigationSeed@@AAEXABVC3DVector@@@Z=@Construct@12")
extern "C" bool __fastcall DoActivationSequence(void* thing) { Log("activate"); CHECK(thing == g_thing); return g_activate; }
#pragma comment(linker, "/alternatename:?DoActivationSequence@CThing@@QAE_NXZ=@DoActivationSequence@4")
extern "C" void __fastcall Kill(void* thing, void*, bool check_locked) { Log("kill"); CHECK(thing == g_thing && !check_locked); }
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
int main()
{
    for (int i = 0; i < 32; ++i) g_worldTable[i] = (void*)Wrong; g_worldTable[16] = (void*)GetMapNumberAt; g_world[0] = g_worldTable; At<void*>(g_manager, 0x28) = g_world;
    for (int bit = 0; bit < 288; ++bit) for (int k = 0; k < 4; ++k) {              // each of the nine words of components with one bit set
        g_made = (k & 1) != 0; g_activate = (k & 2) != 0; g_map = bit * 3 - 5; memset(g_thing, 0, sizeof g_thing); At<void*>(g_thing, 0x5C) = g_driver;
        At<unsigned long>(g_thing, 0x20 + bit / 32 * 4) = 1ul << (bit % 32);
        void* made = Function(77, g_position); CHECK(made == (bit == 88 && k == 3 ? g_thing : 0));
        if (!g_made) EXPECT("map create "); else if (bit == 88) EXPECT("map create construct activate "); else EXPECT("map create kill ");
    }
    for (int w = 0; w < 9; ++w) At<unsigned long>(g_thing, 0x20 + w * 4) = ~0ul; At<unsigned long>(g_thing, 0x28) &= ~(1ul << 24);       // every bit but the 88th
    g_made = g_activate = true; CHECK(Function(77, g_position) == 0); EXPECT("map create kill ");
    printf(g_fails ? "00778de0_TEST FAIL\n" : "00778de0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
