// Behaviour test for 0x00C954F0 bitreverse(x) of sharedbook.c, reached through a caller that shifts the word first, linked with the row object.
#include <cstdio>
extern "C" unsigned int __cdecl vorbis_sharedbook_bitreverse_caller(unsigned int entry, int length);
static unsigned int Rev(unsigned int x) { return vorbis_sharedbook_bitreverse_caller(x, 32); }

int main()
{
    bool ok = Rev(0xdeadbeefu) == 0xf77db57bu && Rev(0x12345678u) == 0x1e6a2c48u && Rev(0xffff0000u) == 0x0000ffffu;
    for (int i = 0; i < 32; ++i) ok &= Rev(1u << i) == 0x80000000u >> i;
    ok &= vorbis_sharedbook_bitreverse_caller(0x5, 4) == 0xau;
    std::printf(ok ? "00c954f0_TEST PASS\n" : "00c954f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
