HEAD='''#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\\n", __LINE__, #c); } } while (0)

struct Counted { void* vtable; long count; };                 // CIVCountedPointeeBase: the count stands at +4
struct Pair { unsigned long first; long bank, name, group; Counted* components; };   // std::pair<unsigned long, CAnimationEntry>, 0x14 bytes
struct Array { Pair* start; Pair* finish; Pair* end; };       // CArray, three words

// malloc and free of the row's object (the runtime library's start-up uses them too: only what comes while g_armed is set is noted):
// a pool; a freed block is filled, so that nothing may read it later
static char g_pool[0x40000]; static unsigned int g_used; static int g_armed, g_mallocs, g_frees; static unsigned int g_size; static void* g_freed;
extern "C" void* __cdecl malloc(size_t n)
{
    char* p = g_pool + g_used; g_used += (unsigned int)((n + 15) & ~15u);
    if (g_armed) { ++g_mallocs; g_size = (unsigned int)n; memset(p, 0x5A, n); }
    return p;
}
extern "C" void __cdecl free(void* p) { if (g_armed) { ++g_frees; g_freed = p; memset(p, 0xEE, 0x14); } }
static void Reset() { g_mallocs = g_frees = 0; g_size = 0; g_freed = 0; }

extern "C" void __fastcall Function(Array* self);
#pragma comment(linker, "/alternatename:@Function@4=%s")

static void Run(Array* a) { g_armed = 1; Function(a); g_armed = 0; }
static Counted g_counted[4];
static Pair* Make(int elements, int room)
{
    static Pair blocks[2][8]; static int which; Pair* p = blocks[which++ & 1]; memset(p, 0, 8 * sizeof(Pair));
    for (int i = 0; i < elements; ++i) { p[i].first = 100 + i; p[i].bank = 7 * i; p[i].name = -1 - i; p[i].group = 40 + i; p[i].components = i == 1 ? 0 : &g_counted[i]; }
    for (int k = 0; k < 4; ++k) g_counted[k].count = 10;
    (void)room; return p;
}
'''
A=HEAD.replace('@Function@4=%s','@Function@4=?DeallocateMemory@?$CArray@U?$pair@KVCAnimationEntry@@@std@@@@QAEXXZ')+'''int main()
{
    // three elements in room for five: each element lets go of its components, the block goes back once, the array is empty
    Array a; a.start = Make(3, 5); a.finish = a.start + 3; a.end = a.start + 5; Pair* block = a.start; Reset();
    Run(&a);
    CHECK(a.start == 0 && a.finish == 0 && a.end == 0);
    CHECK(g_frees == 1 && g_freed == block && g_mallocs == 0);
    CHECK(g_counted[0].count == 9 && g_counted[1].count == 10 && g_counted[2].count == 9 && g_counted[3].count == 10);
    // room without elements: only the block goes back
    a.start = a.finish = Make(0, 2); a.end = a.start + 2; block = a.start; Reset();
    Run(&a);
    CHECK(a.start == 0 && a.finish == 0 && a.end == 0 && g_frees == 1 && g_freed == block && g_counted[0].count == 10);
    // no room: nothing to do
    Reset(); Run(&a);
    CHECK(a.start == 0 && a.finish == 0 && a.end == 0 && g_frees == 0 && g_mallocs == 0);
    printf(g_fails ? "005e3170_TEST FAIL\\n" : "005e3170_TEST PASS\\n");
    return g_fails ? 1 : 0;
}
'''
B=HEAD.replace('@Function@4=%s','@Function@4=?DeallocateUnusedMemory@?$CArray@U?$pair@KVCAnimationEntry@@@std@@@@QAEXXZ')+'''int main()
{
    // three elements in room for six: a new block of exactly three, equal elements in order, the old block freed, no count changed
    Array a; a.start = Make(3, 6); a.finish = a.start + 3; a.end = a.start + 6; Pair* block = a.start; Reset();
    Run(&a);
    CHECK(g_mallocs == 1 && g_size == 3 * sizeof(Pair)); CHECK(g_frees == 1 && g_freed == block);
    CHECK(a.start != 0 && a.start != block && a.finish == a.start + 3 && a.end == a.start + 3);
    for (int i = 0; i < 3; ++i) {
        const Pair& p = a.start[i];
        CHECK(p.first == 100u + i && p.bank == 7 * i && p.name == -1 - i && p.group == 40 + i && p.components == (i == 1 ? 0 : &g_counted[i]));
    }
    CHECK(g_counted[0].count == 10 && g_counted[1].count == 10 && g_counted[2].count == 10);
    // now it is tight: nothing happens
    Array same = a; Reset(); Run(&a);
    CHECK(memcmp(&same, &a, sizeof a) == 0 && g_mallocs == 0 && g_frees == 0);
    // an empty array without a block stays as it is
    memset(&a, 0, sizeof a); Reset(); Run(&a);
    CHECK(a.start == 0 && a.finish == 0 && a.end == 0 && g_mallocs == 0 && g_frees == 0);
    printf(g_fails ? "005e3920_TEST FAIL\\n" : "005e3920_TEST PASS\\n");
    return g_fails ? 1 : 0;
}
'''
open('t18/005e3170.cpp','w').write(A.replace(', int room)',')').replace('    (void)room; return p;','    return p;').replace('Make(3, 5)','Make(3)').replace('Make(0, 2)','Make(0)'))
open('t18/005e3920.cpp','w').write(B.replace(', int room)',')').replace('    (void)room; return p;','    return p;').replace('Make(3, 6)','Make(3)'))
