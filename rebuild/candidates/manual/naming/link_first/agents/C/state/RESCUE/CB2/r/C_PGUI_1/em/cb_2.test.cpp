// Behaviour test for 0x0043CB60, the deleting destructor of CTBaseSingletonNoDefaultAlloc<CPlayerGui>. It links the row's object.
// The first word becomes the class table, whose slot 0 is this function, the rest stays; the object is returned, and with bit 0 of the flag it is freed once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void* __fastcall Destroy(void* object, int, unsigned int flags);

static void* g_freed;
static int g_frees;
void operator delete(void* block) { ++g_frees; g_freed = block; }

static void* T[1] = { (void*)&Destroy };
extern "C" void* __fastcall Destroy(void* o, int, unsigned int f) { *(void***)o = T; if (f & 1) { operator delete(o); operator delete(o); } return o; }
int main()
{
    for (unsigned int flags = 0; flags < 4; ++flags) {
        void* object[2] = { 0, &object[0] };
        g_frees = 0; g_freed = 0;
        if (Destroy(object, 0, flags) != object || g_frees != (int)(flags & 1) || g_freed != (flags & 1 ? (void*)object : 0)) { std::printf("0043cb60_TEST FAIL flags %u\n", flags); return 1; }
        if (!object[0] || *(void**)object[0] != (void*)&Destroy || object[1] != &object[0]) { std::printf("0043cb60_TEST FAIL class table\n"); return 1; }
    }
    std::printf("0043cb60_TEST PASS\n");
    return 0;
}
