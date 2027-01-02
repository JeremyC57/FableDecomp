// Behaviour test for 0x00C94310 libvorbis dipole_hypot (copy of the logic).
#include <cstdio>
#include <cmath>
extern "C" void* __fastcall _vorbis_block_alloc(void*, long) { std::printf("unexpected call\n"); return 0; }
extern "C" float __fastcall dipole_hypot(float a, float b);          // the row's own object
static int near(float a, float b) { float d = a - b; return d < 1e-4f && d > -1e-4f; }
int main()
{
    int ok = near(dipole_hypot(3, 4), 5) && near(dipole_hypot(5, -3), 4) && near(dipole_hypot(3, -5), -4) &&
             near(dipole_hypot(-3, -4), -5) && near(dipole_hypot(-5, 3), -4) && near(dipole_hypot(-3, 5), 4) &&
             near(dipole_hypot(0, 0), 0);
    if (!ok) { std::printf("00c94310_TEST FAIL\n"); return 1; }
    std::printf("00c94310_TEST PASS\n");
    return 0;
}