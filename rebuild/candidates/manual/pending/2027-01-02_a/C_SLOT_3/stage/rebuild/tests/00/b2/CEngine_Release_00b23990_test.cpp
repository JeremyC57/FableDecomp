// Behaviour test for 0x00B23990 CEngine::Release(). It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(linker, "/alternatename:@target@4=?Release@CEngine@@UAEXXZ")
// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
static int gN; static void* gSelf; static unsigned int gFlags; static int gWrong;
void* __fastcall destroy(void* self, int, unsigned int flags) { ++gN; gSelf = self; gFlags = flags; return self; }
void __fastcall other_slot(void*) { ++gWrong; }
extern "C" void __fastcall target(void* self);
int main()
{
    void* table[4] = { (void*)destroy, (void*)other_slot, (void*)other_slot, (void*)other_slot }; void* engine[2] = { table, 0 };
    target(0); int ok = gN == 0;                                     // no engine: nothing happens
    target(engine); ok &= gN == 1 && gSelf == engine && gFlags == 1 && gWrong == 0;      // slot 0, with the flag for the free
    std::printf(ok ? "AUTO_TINY_00b23990_TEST PASS\n" : "00b23990_TEST FAIL\n");
    return ok ? 0 : 1;
}
