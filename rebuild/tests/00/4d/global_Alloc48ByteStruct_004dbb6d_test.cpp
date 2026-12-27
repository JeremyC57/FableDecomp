// Behaviour test for 0x004DBB6D: the base of an empty tree allocates one node and nothing else
#include "../src/compiled/00/4d/global_Alloc48ByteStruct_004dbb6d.cpp"
#include <stdio.h>
#include <string.h>
static double g_storage[4];
static int g_base;
typedef std::pair<const unsigned __int64, CGroupMemberData> TValue;
typedef std::allocator<TValue > TAllocator;
typedef std::_Rb_tree_base<TValue, TAllocator> TBase;

int main()
{
    memset(g_storage, 0xAB, sizeof g_storage);
    TAllocator allocator;
    TBase* base = new (g_storage) TBase(allocator);
    void* node = *(void**)base;
    bool ok = sizeof(TBase) == 4 && base == (TBase*)g_storage && node != 0 && node != (void*)0xABABABABUL && *((unsigned long*)g_storage + 1) == 0xABABABABUL;
    printf(ok ? "ALLOC22_004dbb6d_PASS\n" : "004dbb6d_TEST FAIL\n");
    return ok ? 0 : 1;
}
