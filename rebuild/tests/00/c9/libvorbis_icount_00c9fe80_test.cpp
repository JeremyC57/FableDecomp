// Behaviour test for 0x00C9FE80 icount (libvorbis res0.c): copy of the logic -- number of set bits.
#include <cstdio>
#include <cstdlib>
#pragma comment(linker,"/alternatename:@oggpack_write@12=_not_called")
#pragma comment(linker,"/alternatename:@oggpack_read@8=_not_called")
#pragma comment(linker,"/alternatename:@res0_free_info@4=_not_called")
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
extern "C" int __fastcall icount(unsigned int v);          // the row's own object
int main()
{
    int ok = 1;
    ok &= icount(0) == 0;
    ok &= icount(1) == 1;
    ok &= icount(0xFF) == 8;
    ok &= icount(0x80000000u) == 1;
    ok &= icount(0xFFFFFFFFu) == 32;
    ok &= icount(0x12345678u) == 13;
    if (!ok) { std::printf("00c9fe80_TEST FAIL\n"); return 1; }
    std::printf("00c9fe80_TEST PASS\n");
    return 0;
}