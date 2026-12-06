#include <cstdio>
#include <cstdlib>
// Behaviour of CThingPlayerCreature::Alloc: the class's own operator new(size, flag) with flag false, then the constructor on the block; null stays null.
static int g_flag = -1; static unsigned g_size = 0; static int g_ctor = 0; static bool g_fail = false;
struct T {
    static void* operator new(size_t n, bool flag) { g_size = (unsigned)n; g_flag = flag; return g_fail ? 0 : std::malloc(n); }
    static void operator delete(void* p, bool) { std::free(p); }
    static void operator delete(void* p) { std::free(p); }
    T() { ++g_ctor; }
    char body[0x208];
};
static T* Alloc() { return new (false) T; }
int main()
{
    T* t = Alloc();
    if (!t || g_flag != 0 || g_size != 0x208 || g_ctor != 1) { std::printf("0052b880_TEST FAIL\n"); return 1; }
    delete t; g_fail = true;
    if (Alloc() != 0 || g_ctor != 1) { std::printf("0052b880_TEST FAIL\n"); return 1; }
    std::printf("0052b880_TEST PASS\n");
    return 0;
}