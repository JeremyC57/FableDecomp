// Behaviour test for 0x0043CB60, the deleting destructor of CTBaseSingletonNoDefaultAlloc<CPlayerGui>, on the shared template the row's file instantiates.
// (The row's object is not linked: it also holds CPlayerGui's constructor, which reads a string of an unnamed namespace that a test cannot name.)
// The first word becomes the class table again, whose slot 0 is this function, the rest stays; the object is returned, and with bit 0 of the flag it is freed once.
#include <cstdio>
#include <new>
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
class CPlayerGui;

static void* g_freed;
static int g_frees;
void operator delete(void* block) { ++g_frees; g_freed = block; }

static void* g_table;
static void* __fastcall Wrong(void* o, int, unsigned int f) { if (f & 1) { operator delete(o); operator delete(o); } *(void**)o = g_table; return o; }
int main()
{
    typedef void* (__fastcall* Function)(void* object, int, unsigned int flags);
    for (unsigned int flags = 0; flags < 4; ++flags) {
        void* memory[2] = { 0, 0 };
        new (memory) CTBaseSingletonNoDefaultAlloc<CPlayerGui>;
        void* table = memory[0];
        g_table = table; Function destroy = &Wrong;
        void* other = 0;
        memory[0] = &other; memory[1] = &other;            // as after a derived class: another table, and a member
        g_frees = 0; g_freed = 0;
        if (destroy(memory, 0, flags) != memory || g_frees != (int)(flags & 1) || g_freed != (flags & 1 ? (void*)memory : 0)) { std::printf("0043cb60_TEST FAIL flags %u\n", flags); return 1; }
        if (memory[0] != table || memory[1] != &other) { std::printf("0043cb60_TEST FAIL class table\n"); return 1; }
    }
    std::printf("0043cb60_TEST PASS\n");
    return 0;
}
