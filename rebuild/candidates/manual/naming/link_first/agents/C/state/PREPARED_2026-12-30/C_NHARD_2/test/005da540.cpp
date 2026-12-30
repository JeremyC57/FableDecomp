// Links the row's object: CTCWeapon::GetUnsheatheAnim for a thing that stands and for one that moves in each direction, on both sides of the limit. Expected: the animation for the normal state while it moves, else the one for combat.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" const void* __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetUnsheatheAnim@CTCWeapon@@QBEABVCCharString@@XZ")
static float g_pos[3], g_last[9]; static char g_thing[0x80], g_self[0x10], g_def[0x200];
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Pos@4")
extern "C" const float* __fastcall Pos(const void* self) { CHECK(self == g_thing); return g_pos; }
extern "C" { float Limit = 0.25f; }
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Limit")
int main()
{
    int i, k; static const float moves[6] = { 0.0f, 0.2f, 0.24f, 0.26f, 0.5f, 3.0f };
    At<void*>(g_self, 4) = g_thing; At<void*>(g_self, 0xC) = g_def; At<void*>(g_thing, 0x60) = g_last;
    for (i = 0; i < 9; ++i) g_last[i] = 100.0f * (i + 1);            // the last position is the third vector
    for (i = 0; i < 3; ++i) for (k = -5; k < 6; ++k) {
        float d = k < 0 ? -moves[-k] : moves[k]; g_pos[0] = 700.0f; g_pos[1] = 800.0f; g_pos[2] = 900.0f; g_pos[i] += d;
        CHECK(Row(g_self) == g_def + (d > 0.25f || d < -0.25f ? 0xD8 : 0xD4));
    }
    for (i = 0; i < 3; ++i) { g_pos[0] = 700.2f; g_pos[1] = 800.2f; g_pos[2] = 900.2f; g_pos[i] = 100.0f * (i + 7); CHECK(Row(g_self) == g_def + 0xD8); }   // two short ways together are over the limit
    g_pos[0] = 0; At<long>(g_pos, 0) = 0x7FC00000; CHECK(Row(g_self) == g_def + 0xD4);      // a position that is no number
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("005da540_TEST PASS\n");
    return 0;
}
