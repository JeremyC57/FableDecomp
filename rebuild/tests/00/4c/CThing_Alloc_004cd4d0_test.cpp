// Behaviour test for 0x004CD4D0 CThing::Alloc(): asks the thing manager (flag false); on yes allocates 0x98 bytes and constructs a thing of
// class type 15 there; on no returns null without allocating or constructing.
#include <cstdio>
#include <cstdlib>

static int g_allocs = 0, g_ctors = 0; static bool g_lastFlag = true; static bool g_accept = true;
struct ClassFactory { bool CanAllocateClassInfo(bool f) const { g_lastFlag = f; return g_accept; } };
static ClassFactory g_tm;
struct Thing { unsigned long type; unsigned char body[0x98 - 4]; };
static void* ThingNew(unsigned size, bool flag)
{
    if (g_tm.CanAllocateClassInfo(flag)) { ++g_allocs; return std::malloc(size); }
    return 0;
}
static Thing* Construct(void* p, unsigned long type) { ++g_ctors; Thing* t = (Thing*)p; t->type = type; return t; }
static Thing* Alloc()
{
    void* p = ThingNew(sizeof(Thing), false);
    return p ? Construct(p, 15) : 0;
}

int main()
{
    Thing* t = Alloc();
    if (!t || t->type != 15 || g_allocs != 1 || g_ctors != 1 || g_lastFlag) { std::printf("004cd4d0_TEST FAIL\n"); return 1; }
    g_accept = false;
    if (Alloc() || g_allocs != 1 || g_ctors != 1) { std::printf("004cd4d0_TEST FAIL\n"); return 1; }
    std::free(t);
    std::printf("004cd4d0_TEST PASS\n");
    return 0;
}