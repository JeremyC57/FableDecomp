//T CThingAICreature::RandomiseMovementSpeed: speed plus or minus a random part of speed * variation, drawn from the creature's number with the generator x * 0x24A1 + 0x24DF turned right by 13
#include <math.h>
extern "C" unsigned long __fastcall Turn13(unsigned long x) { return x >> 13 | x << 19; }
//A 00497890 Turn13 4
extern "C" float __fastcall FloatRandom(float range, unsigned long* seed); extern "C" void __fastcall Function(void* creature, void*, float* speed);
//OWN 12
//X 004978a0 FloatRandom 8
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
