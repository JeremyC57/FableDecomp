// Behaviour test for 0x00A4C1C0, C3DAnimation2::Sizeof(). It links the row's object.
// It gives the size of the animation itself, 0x7C bytes, and that of all the blocks its memory pool holds; the animation does not change.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Sizeof@4=?Sizeof@C3DAnimation2@@QBEKXZ")
#pragma comment(linker, "/alternatename:?CalculateMemoryAllocatedByPool@CSimpleMemoryPool@@QBEKXZ=@ByPool@4")
#pragma comment(linker, "/alternatename:?CalculateMemoryAllocatedByClient@CSimpleMemoryPool@@QBEKXZ=@ByClient@4")
#pragma comment(linker, "/alternatename:?SetCapacity@CSimpleMemoryPool@@QAEXK@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Pool { int Unused; };
struct Animation { unsigned char Before[0x30]; Pool* Allocator; unsigned char After[0x48]; };
extern "C" unsigned long __fastcall Sizeof(const Animation* animation);

static const Pool* g_pool;
static unsigned long g_size;
static int g_calls;
extern "C" unsigned long __fastcall ByPool(const Pool* pool) { g_pool = pool; ++g_calls; return g_size; }
extern "C" unsigned long __fastcall ByClient(const Pool*) { return g_size + 1; }   // the bytes handed out, used by GetAllocationSize()

int main()
{
    static const unsigned long values[3] = { 0, 4096, 0x12345678 };
    for (int i = 0; i < 3; ++i) {
        Pool pool; Animation animation, same;
        std::memset(&animation, 0xCD, sizeof animation);
        animation.Allocator = &pool; same = animation;
        g_pool = 0; g_size = values[i]; g_calls = 0;
        if (Sizeof(&animation) != values[i] + 0x7C || g_calls != 1 || g_pool != &pool || std::memcmp(&animation, &same, sizeof same)) { std::printf("00a4c1c0_TEST FAIL line %d\n", __LINE__); return 1; }
    }
    std::printf("PASS_00a4c1c0\n");
    return 0;
}
