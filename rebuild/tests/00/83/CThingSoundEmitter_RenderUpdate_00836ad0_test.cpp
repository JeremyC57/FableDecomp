// Links the row's object: CThingSoundEmitter::RenderUpdate. Every case of its flags against the calls written out by hand: a dead emitter does nothing; the base
// class may end it; the attached thing gone: Kill, or the loops stop when it plays on; a silent emitter is killed; a living attached thing moves the sound to its
// position; then the sound is updated. The base RenderUpdate, Kill, GetPItem, GetPosition and the table of the sound emitter are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" bool __fastcall Row(void* self, int, const void* info);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?RenderUpdate@CThingSoundEmitter@@UAE_NPBVCInterpolationInfo@@@Z")
#pragma comment(linker, "/alternatename:?RenderUpdate@CThing@@UAE_NPBVCInterpolationInfo@@@Z=@BaseUpdate@12")
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?GetPosition@CTCPhysicsBase@@QBE?AVC3DVector@@M@Z=@GetPosition@16")
static char g_log[64]; static int g_logs; static unsigned char g_self[0x100], g_thing[0x100]; static void* g_item; static bool g_baseTrue, g_playing; static long g_info[2]; static char g_physics;
static float g_moved[3];
static void Log(char c) { g_log[g_logs++] = c; g_log[g_logs] = 0; }
extern "C" bool __fastcall BaseUpdate(void* self, int, const void* info) { CHECK(self == g_self && info == g_info); Log('B'); return g_baseTrue; }
extern "C" void __fastcall Kill(void* self, int, bool now) { CHECK(self == g_self && now); Log('K'); }
extern "C" void* __fastcall GetItem(void* self, int) { CHECK(self == g_self + 0x9D); return g_item; }
extern "C" float* __fastcall GetPosition(void* self, int, float* result, float when) { CHECK(self == &g_physics && when == 0.375f); result[0] = 1; result[1] = 2; result[2] = 3; Log('G'); return result; }
static int __fastcall Wrong(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall StopLoops(void*, int) { Log('S'); }
static bool __fastcall Playing(void*, int) { Log('P'); return g_playing; }
static void __fastcall Move(void*, int, const float* to) { std::memcpy(g_moved, to, 12); Log('M'); }
static void __fastcall Update(void*, int) { Log('U'); }
int main()
{
    void* table[24]; void* sound[2]; int c, i;
    for (i = 0; i < 24; ++i) table[i] = (void*)Wrong; table[0x2C / 4] = (void*)StopLoops; table[0x4C / 4] = (void*)Playing; table[0x40 / 4] = (void*)Move; table[0x38 / 4] = (void*)Update; sound[0] = table;
    for (c = 0; c < 192; ++c) {
        bool dead = (c & 1) != 0, attached = (c & 2) != 0, goesOn = (c & 4) != 0; int thing = c >> 6; char want[16]; bool result = false, alive = thing == 2; int n = 0;
        g_baseTrue = (c & 8) != 0; g_playing = (c & 16) != 0; std::memset(g_self, 0xA4, sizeof(g_self)); std::memset(g_thing, 0xA4, sizeof(g_thing)); if (thing == 1) g_thing[0x91] |= 1; if (dead) g_self[0x91] |= 1;
        g_self[0x9C] = attached; g_self[0xA5] = goesOn; At<void*>(g_self, 0x98) = sound; At<void*>(g_thing, 0x60) = &g_physics; g_item = thing ? g_thing : 0; ((float*)g_info)[0] = 8; ((float*)g_info)[1] = 0.375f; g_logs = 0; g_log[0] = 0; g_moved[0] = g_moved[1] = g_moved[2] = 0;
        if (!dead) {
            want[n++] = 'B';
            if (g_baseTrue) result = true;
            else if (attached && !alive && !goesOn) { want[n++] = 'K'; result = true; }
            else { if (attached && !alive) want[n++] = 'S'; want[n++] = 'P'; if (!g_playing) { want[n++] = 'K'; result = true; } else { if (attached && alive) { want[n++] = 'G'; want[n++] = 'M'; } want[n++] = 'U'; } }
        }
        want[n] = 0;
        CHECK(Row(g_self, 0, g_info) == result); CHECK(std::strcmp(g_log, want) == 0); CHECK(!std::strchr(want, 'M') || (g_moved[0] == 1 && g_moved[1] == 2 && g_moved[2] == 3));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00836ad0_TEST PASS\n");
    return 0;
}
