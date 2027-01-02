// Behaviour test for 0x004E3E69 CReplaceableMeshDef::GetSizeofClass(). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@4=?GetSizeofClass@CReplaceableMeshDef@@UAEKXZ")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
extern "C" unsigned long __fastcall target(void* self);
int main()
{
    int ok = target(0) == 52 && target((void*)0x1234) == 52;      // the object is not read
    std::printf(ok ? "AUTO_TINY_004e3e69_TEST PASS\n" : "004e3e69_TEST FAIL\n");
    return ok ? 0 : 1;
}
