// Behaviour test for 0x004DE912 CFishingDef::GetSizeofClass(). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@4=?GetSizeofClass@CFishingDef@@UAEKXZ")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
extern "C" unsigned long __fastcall target(void* self);
int main()
{
    int ok = target(0) == 124 && target((void*)0x1234) == 124;      // the object is not read
    std::printf(ok ? "AUTO_TINY_004de912_TEST PASS\n" : "004de912_TEST FAIL\n");
    return ok ? 0 : 1;
}
