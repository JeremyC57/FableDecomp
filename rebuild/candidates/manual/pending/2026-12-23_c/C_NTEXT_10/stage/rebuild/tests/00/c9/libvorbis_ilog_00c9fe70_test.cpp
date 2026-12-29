// Behaviour test for 0x00C9FE70 ilog(v) of res0.c, reached through a caller: the bit length of v, linked with the row object.
#include <cstdio>
extern "C" int __cdecl vorbis_res0_ilog_caller(unsigned int v);

int main()
{
    static const unsigned int v[8] = { 0, 1, 2, 3, 255, 256, 2048, 0x80000000u }; static const int want[8] = { 0, 1, 2, 2, 8, 9, 12, 32 };
    bool ok = true; for (int i = 0; i < 8; ++i) ok &= vorbis_res0_ilog_caller(v[i]) == want[i];
    std::printf(ok ? "00c9fe70_TEST PASS\n" : "00c9fe70_TEST FAIL\n");
    return ok ? 0 : 1;
}
