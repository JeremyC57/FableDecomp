// The deleting destructor of CItemTable puts the root table back, frees only when bit 0 of the flags is set, and returns the object.
#include "../src/compiled/00/c1/CVtable012b3444_ScalarDeletingDestructor_00c1ede0.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows.
long CItemTable::GetMaxRowCount() { return -71; }
long CItemTable::GetMaxColumnCount() { return -72; }
void CItemTable::Validate() { }
long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
struct STable : CItemTable {                            // a table with every slot, to have an object that is no CItemTable alone
    virtual unsigned long GetType() { return 0; } virtual long GetMaxRowCount() { return 7; } virtual long Insert(unsigned long, CTableEntry*) { return 0; }
    virtual unsigned long GetColumnCount(unsigned long) { return 0; } virtual unsigned long GetRowCount() { return 0; } virtual CTableEntry* GetAt(unsigned long, unsigned long) { return 0; }
    virtual CTableEntry* GetByIndex(unsigned long) { return 0; } virtual void Remove(unsigned long, unsigned long) { }
};
struct SCall { };
static long g_atFree;
static void* CallSlot(void** table, int slot, void* object, unsigned int flags)    // the deleting destructor through its slot, as the compiler calls it
{
    union { void* address; void* (SCall::*method)(unsigned int); } u; u.address = table[slot];
    return (reinterpret_cast<SCall*>(object)->*u.method)(flags);
}
static int g_freed; static void* g_block;
void operator delete(void* block) { ++g_freed; g_block = block; g_atFree = *static_cast<long*>(block); }
#define CHECK(x) if (!(x)) { std::printf("00c1ede0 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[2] = { 0, 0x2222 }; int i; static const unsigned int flags[4] = { 0, 1, 2, 3 };
    CItemTable* object = new (m) STable; object->CItemTable::~CItemTable(); void** root = *reinterpret_cast<void***>(m);
    for (i = 0; i < 4; ++i) {
        new (m) STable; CHECK(*reinterpret_cast<void***>(m) != root);
        g_freed = 0; g_block = 0;
        CHECK(CallSlot(root, 11, m, flags[i]) == m && *reinterpret_cast<void***>(m) == root && m[1] == 0x2222);
        CHECK(g_freed == static_cast<int>(flags[i] & 1) && g_block == (flags[i] & 1 ? m : 0));
    }
    std::printf("00c1ede0_TEST PASS\n");
    return 0;
}
