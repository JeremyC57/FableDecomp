// Behaviour test for 0x007479B0 CTCStealth::UpdateHearability: links the row object. The test checks the silent cases (sneaking, no definition, no movement), the multiplier for each speed, and the noise with its creator.
// No class body is defined here: the functions are reached through extern "C" __fastcall names mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

struct Vec { float x, y, z; };
static long g_self[20];
static long g_def[20];
static long g_thing[48];
static long g_physics[16];
static long g_noise[48];
static Vec g_pos = { 5, 6, 7 };
static int g_defs, g_created, g_creators, g_order;
static float g_radius;
static char g_name[16];
extern "C" const float notional_zero = 1e-4f;                // DELTA_NOTIONAL_ZERO
extern "C" const Vec* __fastcall get_pos(void* self) { return self == g_thing ? &g_pos : 0; }
extern "C" float __fastcall audibility(void* self) { return self == g_self ? 0.5f : 99.0f; }
extern "C" void* __fastcall definitions(void* self) { return self == g_self ? &g_defs : 0; }
extern "C" void* __fastcall string_make(void* self, int edx_unused, const char* text, long length) { strcpy(g_name, text); *(char**)self = g_name; return self; }
extern "C" void __fastcall string_free(void* self) { ++g_order; }
extern "C" long __fastcall index_of(void* self, int edx_unused, const void* name) { return self == &g_defs && *(char**)name == g_name && !strcmp(g_name, "SIMPLE_NOISE") ? 77 : -1; }
extern "C" void* __fastcall noise_make(long index, const Vec* pos, float radius) { if (index == 77 && pos == &g_pos) { ++g_created; g_radius = radius; } return g_noise; }
extern "C" void __fastcall noise_creator(void* self, int edx_unused, const void* creator) { if (self == g_noise && creator == g_thing) ++g_creators; }
static float __fastcall walk_speed(void* self, int edx_unused, const Vec* pos) { return self == g_thing && pos == &g_pos ? 1.0f : 99.0f; }
static float __fastcall jog_speed(void* self, int edx_unused, const Vec* pos) { return self == g_thing && pos == &g_pos ? 3.0f : 99.0f; }
static void* g_table[82];
extern "C" void __fastcall row(void* self);
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@get_pos@4")
#pragma comment(linker, "/alternatename:?GetAudibilityMultiplier@CTCStealth@@QBEMXZ=@audibility@4")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@definitions@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@string_make@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@string_free@4")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@index_of@12")
#pragma comment(linker, "/alternatename:?Create@CThingNoise@@SIPAV1@JABVC3DVector@@M@Z=@noise_make@12")
#pragma comment(linker, "/alternatename:?SetCreator@CThingNoise@@QAEXABVCThing@@@Z=@noise_creator@12")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_notional_zero")
#pragma comment(linker, "/alternatename:@row@4=?UpdateHearability@CTCStealth@@AAEXXZ")

static float move(float x, float y, float z)
{
    Vec* at = (Vec*)((char*)g_physics + 0xc); Vec* before = (Vec*)((char*)g_physics + 0x18);
    before->x = 1; before->y = 2; before->z = 3; at->x = 1 + x; at->y = 2 + y; at->z = 3 + z;
    row(g_self);
    return *(float*)((char*)g_self + 0x14);                  // DistanceCanBeHeardFrom
}

int main(void)
{
    int bad = 0;
    g_table[79] = (void*)walk_speed; g_table[80] = (void*)jog_speed;
    g_thing[0] = (long)g_table; g_thing[0x60 / 4] = (long)g_physics;
    g_self[1] = (long)g_thing; g_self[0x1c / 4] = (long)g_def;
    float* def = (float*)((char*)g_def + 0x28);              // distance; multipliers for running, jogging, walking
    def[0] = 10.0f; def[1] = 4.0f; def[2] = 2.0f; def[3] = 1.0f;
    if (move(0, 0, 0) != 0.0f || g_created) bad = 1;
    if (move(3, 4, 0) != 20.0f || g_created != 1 || g_radius != 20.0f || g_creators != 1) bad = 2;
    if (move(0, 0, 2) != 10.0f || g_created != 2 || g_creators != 2) bad = 3;
    if (move(0, 0.5f, 0) != 5.0f || g_created != 3 || g_creators != 3) bad = 4;
    ((char*)g_noise)[0x91] = 1;                              // a dead noise gets no creator
    if (move(0, 0.5f, 0) != 5.0f || g_created != 4 || g_creators != 3 || g_order != 4) bad = 5;
    ((char*)g_self)[0xf] = 1;                                // Sneaking
    if (move(3, 4, 0) != 0.0f || g_created != 4) bad = 6;
    ((char*)g_self)[0xf] = 0; g_self[0x1c / 4] = 0;          // no definition
    if (move(3, 4, 0) != 0.0f || g_created != 4) bad = 7;
    if (bad) { printf("007479b0_TEST FAIL %d\n", bad); return 1; }
    printf("007479b0_TEST PASS\n");
    return 0;
}
