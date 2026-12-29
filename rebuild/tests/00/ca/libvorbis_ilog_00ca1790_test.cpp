// Behaviour test for 0x00CA1790 ilog(v) of floor1.c, reached through a caller: the bit length of v, linked with the row object.
#include <cstdio>
extern "C" int __cdecl vorbis_floor1_ilog_caller(unsigned int v);

int main()
{
    static const unsigned int v[8] = { 0, 1, 2, 3, 255, 256, 2048, 0x80000000u }; static const int want[8] = { 0, 1, 2, 2, 8, 9, 12, 32 };
    bool ok = true; for (int i = 0; i < 8; ++i) ok &= vorbis_floor1_ilog_caller(v[i]) == want[i];
    std::printf(ok ? "00ca1790_TEST PASS\n" : "00ca1790_TEST FAIL\n");
    return ok ? 0 : 1;
}
