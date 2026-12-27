// Behaviour test for 0x00A4C1D0, C3DAnimation2::SetAllocationCapacity(capacity). It links the row's object.
// The capacity goes to the memory pool of the animation, once; the animation itself does not change.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@SetAllocationCapacity@12=?SetAllocationCapacity@C3DAnimation2@@QAEXK@Z")
#pragma comment(linker, "/alternatename:?SetCapacity@CSimpleMemoryPool@@QAEXK@Z=@SetCapacity@12")
#pragma comment(linker, "/alternatename:?CalculateMemoryAllocatedByPool@CSimpleMemoryPool@@QBEKXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CalculateMemoryAllocatedByClient@CSimpleMemoryPool@@QBEKXZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Pool { int Unused; };
struct Animation { unsigned char Before[0x30]; Pool* Allocator; unsigned char After[0x48]; };
extern "C" void __fastcall SetAllocationCapacity(Animation* animation, int, unsigned long capacity);

static Pool* g_pool;
static unsigned long g_capacity;
static int g_calls;
extern "C" void __fastcall SetCapacity(Pool* pool, int, unsigned long capacity) { g_pool = pool; g_capacity = capacity; ++g_calls; }

int main()
{
    static const unsigned long values[4] = { 0, 1, 0x1234, 0xFFFFFFFF };
    for (int i = 0; i < 4; ++i) {
        Pool pool; Animation animation, same;
        std::memset(&animation, 0xCD, sizeof animation);
        animation.Allocator = &pool; same = animation;
        g_pool = 0; g_capacity = 77; g_calls = 0;
        SetAllocationCapacity(&animation, 0, values[i]);
        if (g_calls != 1 || g_pool != &pool || g_capacity != values[i] || std::memcmp(&animation, &same, sizeof same)) { std::printf("00a4c1d0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("00a4c1d0_TEST PASS\n");
    return 0;
}
