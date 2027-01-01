// Behaviour test for 0x00830260, CThingAICreature::RandomiseMovementSpeed: speed plus or minus a random part of speed * variation, drawn from the creature's number with the generator x * 0x24A1 + 0x24DF turned right by 13. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
#include <math.h>
extern "C" unsigned long __fastcall Turn13(unsigned long x) { return x >> 13 | x << 19; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn13@4")
extern "C" float __fastcall FloatRandom(float range, unsigned long* seed); extern "C" void __fastcall Function(void* creature, void*, float* speed);
#pragma comment(linker, "/alternatename:@Function@12=?RandomiseMovementSpeed@CThingAICreature@@IAEXAAM@Z")
#pragma comment(linker, "/alternatename:@FloatRandom@8=?GFFloatRandom@@YIMMPAK@Z")
static float Want(float range, unsigned long* seed) { unsigned long x = *seed * 0x24A1 + 0x24DF; *seed = x = x >> 13 | x << 19; double r = (double)range * 65536.0; return r > 0.0001 ? (float)(fmod((double)x, r) / 65536.0) : 0.0f; }
int main()
{
    static int creature[0x40]; static float definition[0x30]; *(float**)((char*)creature + 0xE0) = definition; int down = 0;
    for (int turn = 0; turn < 20000; ++turn) {
        float range = turn % 50 == 0 ? 0.0f : turn % 50 == 1 ? -1.5f : (float)Random(100000) / (float)(1 + Random(5000)); unsigned long a = (unsigned long)Random(1 << 20) * 4099u + turn, b = a;
        float want = Want(range, &a), got = FloatRandom(range, &b); CHECK(got == want && a == b && (range <= 0 ? got == 0 : got >= 0 && got < range + 0.001f));
        float speed = (float)Random(1000) / 64.0f, was = speed; definition[0x2C] = (float)Random(100) / 128.0f; unsigned long id = creature[6] = (unsigned long)Random(1 << 20) * 8191u + turn;
        float delta = Want(was * definition[0x2C], &id); if (!(Turn13(id * 0x24A1 + 0x24DF) & 1)) { delta = -delta; ++down; } Function(creature, 0, &speed); CHECK(speed == (float)(delta + was));
    }
    CHECK(down > 8000 && down < 12000);
    printf(g_fails ? "00830260_TEST FAIL\n" : "00830260_TEST PASS\n");
    return g_fails ? 1 : 0;
}
