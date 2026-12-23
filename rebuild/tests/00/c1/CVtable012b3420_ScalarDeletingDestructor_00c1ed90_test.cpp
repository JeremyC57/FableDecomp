// The deleting destructor of CItem puts the root table back, frees only when bit 0 of the flags is set, and returns the object.
#include "../src/compiled/00/c1/CVtable012b3420_ScalarDeletingDestructor_00c1ed90.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows.
static long g_rootName[1];
const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(g_rootName); }
struct SNamed : CItem {                                 // an item with every slot, to have an object that is no CItem alone
    virtual const unsigned long& GetKey() const { return *reinterpret_cast<const unsigned long*>(this); } virtual const unsigned long& GetHash() const { return *reinterpret_cast<const unsigned long*>(this); } virtual const CString& GetName() { return *reinterpret_cast<const CString*>(this); }
    virtual void Validate() { } virtual unsigned long GetKeyType() { return 0; } virtual CItemTable* GetTable() { return 0; }
    virtual void Attach(CItemDispatcher*) { } virtual void Detach(CItemDispatcher*) { }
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
#define CHECK(x) if (!(x)) { std::printf("00c1ed90 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[2] = { 0, 0x2222 }; int i; static const unsigned int flags[4] = { 0, 1, 2, 3 };
    CItem* object = new (m) SNamed; object->CItem::~CItem(); void** root = *reinterpret_cast<void***>(m);
    for (i = 0; i < 4; ++i) {
        new (m) SNamed; CHECK(*reinterpret_cast<void***>(m) != root);
        g_freed = 0; g_block = 0;
        CHECK(CallSlot(root, 8, m, flags[i]) == m && *reinterpret_cast<void***>(m) == root && m[1] == 0x2222);
        CHECK(g_freed == static_cast<int>(flags[i] & 1) && g_block == (flags[i] & 1 ? m : 0));
    }
    std::printf("00c1ed90_TEST PASS\n");
    return 0;
}
