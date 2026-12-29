// Behaviour test for 0x00C9EC20 ilog(v) of mapping0.c, reached through a caller: the bit length of v - 1, linked with the row object.
#include <cstdio>
extern "C" int __cdecl vorbis_mapping0_ilog_caller(unsigned int v);

int main()
{
    static const unsigned int v[8] = { 0, 1, 2, 3, 256, 257, 2048, 0xffffffffu }; static const int want[8] = { 0, 0, 1, 2, 8, 9, 11, 32 };
    bool ok = true; for (int i = 0; i < 8; ++i) ok &= vorbis_mapping0_ilog_caller(v[i]) == want[i];
    std::printf(ok ? "00c9ec20_TEST PASS\n" : "00c9ec20_TEST FAIL\n");
    return ok ? 0 : 1;
}
