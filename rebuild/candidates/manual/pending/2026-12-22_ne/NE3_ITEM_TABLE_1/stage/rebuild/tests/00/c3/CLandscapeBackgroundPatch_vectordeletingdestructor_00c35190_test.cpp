// The deleting destructor of CSingleItemTable destroys, frees only when bit 0 of the flags is set, and returns the object.
#include "../src/compiled/00/c3/CLandscapeBackgroundPatch_vectordeletingdestructor_00c35190.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows.
CSingleItemTable::CSingleItemTable() : m_pEntry(0) { }
long CItemTable::GetMaxRowCount() { return -71; }
long CItemTable::GetMaxColumnCount() { return -72; }
void CItemTable::Validate() { }
long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
unsigned long CSingleItemTable::GetType() { return 81; }
long CSingleItemTable::Insert(unsigned long, CTableEntry*) { return 82; }
unsigned long CSingleItemTable::GetColumnCount(unsigned long) { return 83; }
unsigned long CSingleItemTable::GetRowCount() { return 84; }
CTableEntry* CSingleItemTable::GetAt(unsigned long, unsigned long) { return 0; }
CTableEntry* CSingleItemTable::GetByIndex(unsigned long) { return 0; }
void CSingleItemTable::Remove(unsigned long, unsigned long) { }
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
#define CHECK(x) if (!(x)) { std::printf("00c35190 FAIL: %s\n", #x); return 1; }
int main()
{
    long t[1]; CItemTable* none = new (t) STable; none->CItemTable::~CItemTable();
    long m[2]; int i; static const unsigned int flags[4] = { 0, 1, 2, 3 };
    for (i = 0; i < 4; ++i) {
        new (m) CSingleItemTable(static_cast<CItemEmitVftable*>(0)); void** table = *reinterpret_cast<void***>(m);
        CHECK(m[0] != t[0]); m[1] = 0x2222; g_freed = 0; g_block = 0; g_atFree = 0;
        CHECK(CallSlot(table, 11, m, flags[i]) == m && m[0] == t[0] && m[1] == 0x2222);
        CHECK(g_atFree == (flags[i] & 1 ? t[0] : 0));
        CHECK(g_freed == static_cast<int>(flags[i] & 1) && g_block == (flags[i] & 1 ? m : 0));
    }
    std::printf("CLandscapeBackgroundPatch_00c35190_TEST PASS\n");
    return 0;
}
