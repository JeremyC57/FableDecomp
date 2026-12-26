#include <cstdio>
// The row's own file: the destructor of libpk's array owner, the unsigned long instance.
#include "../src/compiled/00/c3/CActiveFile_OnReadFinished_00c3b650.cpp"

static int g_freed = 0;
static void* g_last = 0;

void __cdecl operator delete[](void* p) { g_freed++; g_last = p; }

int main()
{
    unsigned long dummy = 0;
    PKCAutoDeleteArray<unsigned long> a;
    a.Data = &dummy;
    a.~PKCAutoDeleteArray<unsigned long>();
    if (g_freed != 1) { printf("FAIL freed=%d\n", g_freed); return 1; }
    if (g_last != &dummy) { printf("FAIL ptr\n"); return 1; }
    if (a.Data != 0) { printf("FAIL notnull\n"); return 1; }

    // no array: nothing is freed
    PKCAutoDeleteArray<unsigned long> b;
    b.~PKCAutoDeleteArray<unsigned long>();
    if (g_freed != 1) { printf("FAIL freed2=%d\n", g_freed); return 1; }

    printf("ONREADFINISHED_OK\n");
    return 0;
}
