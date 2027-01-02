// Behaviour test for 0x00C92640 libvorbis unitnorm (copy of the logic).
#include <cstdio>
#include <cstring>
#include <cmath>
extern "C" { double (__cdecl* _imp__floor)(double) = std::floor; }   // the import of floor
typedef unsigned int u32;
extern "C" float __fastcall unitnorm(float x);          // the row's own object
static float from_bits(u32 i) { float f; std::memcpy(&f, &i, 4); return f; }
int main()
{
    float negzero = from_bits(0x80000000u);                  /* VC7.1 folds a -0.0f literal to +0.0 */
    int ok = unitnorm(3.5f) == 1.0f && unitnorm(from_bits(0x40490fdbu)) == 1.0f && unitnorm(-0.25f) == -1.0f && unitnorm(0.0f) == 1.0f &&
             unitnorm(negzero) == -1.0f && unitnorm(1e-30f) == 1.0f && unitnorm(-12345.0f) == -1.0f;
    if (!ok) { std::printf("00c92640_TEST FAIL\n"); return 1; }
    std::printf("00c92640_TEST PASS\n");
    return 0;
}