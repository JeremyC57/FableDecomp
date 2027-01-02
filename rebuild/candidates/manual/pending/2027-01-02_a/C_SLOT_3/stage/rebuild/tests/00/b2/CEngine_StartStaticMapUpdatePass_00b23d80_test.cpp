// Behaviour test for 0x00B23D80 CEngine::StartStaticMapUpdatePass(...). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@24=?StartStaticMapUpdatePass@CEngine@@UAEXABVCWideString@@JABVCStaticMapGenerationVisibiilityInfo@@ABV?$CArray@VCCharString@@@@@Z")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
extern "C" void __fastcall target(void* self, int, const void* name, long pass, const void* info, const void* list);
int main()
{
    unsigned char o[4][32], was[4][32]; for (int i = 0; i < 4; ++i) std::memset(o[i], 0x21 + i, 32); std::memcpy(was, o, sizeof o);
    int before = 0x5A5A, after = 0xA5A5;
    for (int k = 0; k < 64; ++k) target(o[0], 0x1234, o[1], k, o[2], o[3]);                // does nothing and takes its four arguments off the stack
    int ok = std::memcmp(was, o, sizeof o) == 0 && before == 0x5A5A && after == 0xA5A5;
    std::printf(ok ? "AUTO_TINY_00b23d80_TEST PASS\n" : "00b23d80_TEST FAIL\n");
    return ok ? 0 : 1;
}
