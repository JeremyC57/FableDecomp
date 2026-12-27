#include <cstdio>
// The deleting destructor of CTCShotDefinitionMultiArrow, 0x007BE696: runs the base's destructor, frees the object only if bit 0 of the flags is set, returns the object.
static int g_destroyed = 0, g_freed = 0; static void* g_last = 0;
struct CShotBase
{
    virtual ~CShotBase() { ++g_destroyed; g_last = this; }
    static void operator delete(void* block) { ++g_freed; g_last = block; }
};
struct CMultiArrow : CShotBase { int Shots; };
typedef void* (__fastcall* DeletingDestructor)(void* self, void*, unsigned int flags);

int main()
{
    CMultiArrow* shot = new CMultiArrow;
    DeletingDestructor function = (*reinterpret_cast<DeletingDestructor**>(shot))[0];
    bool ok = function(shot, 0, 0) == shot && g_destroyed == 1 && g_freed == 0 && g_last == shot;
    CMultiArrow* second = new CMultiArrow;
    ok = ok && function(second, 0, 1) == second && g_destroyed == 2 && g_freed == 1 && g_last == second;
    if (!ok) { std::printf("FAIL_007be696\n"); return 1; }
    std::printf("PASS_007be696\n");
    return 0;
}
