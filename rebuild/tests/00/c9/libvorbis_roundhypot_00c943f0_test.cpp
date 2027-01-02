// Behaviour test for 0x00C943F0 libvorbis round_hypot (copy of the logic).
#include <cstdio>
#include <cmath>
extern "C" void* __fastcall _vorbis_block_alloc(void*, long) { std::printf("unexpected call\n"); return 0; }
extern "C" float __fastcall round_hypot(float a, float b);          // the row's own object
static int near(float a, float b) { float d = a - b; return d < 1e-4f && d > -1e-4f; }
int main()
{
    int ok = near(round_hypot(3, 4), 5) && near(round_hypot(4, -3), 5) && near(round_hypot(3, -4), -5) &&
             near(round_hypot(-3, -4), -5) && near(round_hypot(-4, 3), -5) && near(round_hypot(-3, 4), 5);
    if (!ok) { std::printf("00c943f0_TEST FAIL\n"); return 1; }
    std::printf("00c943f0_TEST PASS\n");
    return 0;
}