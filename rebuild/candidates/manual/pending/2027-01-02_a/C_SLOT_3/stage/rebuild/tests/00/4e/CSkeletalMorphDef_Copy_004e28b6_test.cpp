// Behaviour test for 0x004E28B6 CSkeletalMorphDef::Copy(const CDefClassBase*). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@12=?Copy@CSkeletalMorphDef@@UAEXPBVCDefClassBase@@@Z")
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@assign_base@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@QAEAAV01@ABV01@@Z=@assign_list@12")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
static char gLog[8]; static int gN; static void* gTo[2]; static const void* gFrom[2];
extern "C" void* __fastcall assign_base(void* self, int, const void* other) { if (gN < 7) gLog[gN++] = 'b'; gTo[0] = self; gFrom[0] = other; return self; }
extern "C" void* __fastcall assign_list(void* self, int, const void* other) { if (gN < 7) gLog[gN++] = 'l'; gTo[1] = self; gFrom[1] = other; return self; }
extern "C" void __fastcall target(void* self, int, const void* other);
int main()
{
    unsigned char a[64], b[64], a0[64], b0[64]; std::memset(a, 0x31, 64); std::memset(b, 0x42, 64); std::memcpy(a0, a, 64); std::memcpy(b0, b, 64);
    target(a, 0x1234, b);
    // the base is copied first, then the list at +0x28; every other byte stays
    int ok = std::strcmp(gLog, "bl") == 0 && gTo[0] == a && gFrom[0] == b && gTo[1] == a + 0x28 && gFrom[1] == b + 0x28;
    ok &= std::memcmp(a, a0, 64) == 0 && std::memcmp(b, b0, 64) == 0;
    std::printf(ok ? "COPY_OK\n" : "004e28b6_TEST FAIL\n");
    return ok ? 0 : 1;
}
