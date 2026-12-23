// ~CNamedItem destroys the name once and leaves the root tables of both parts behind; the key and the entry stay.
#include "../src/compiled/00/c2/CVtable012b3420Derived00c202f0_CVtable012b3420Derived00c202f0_00c202f0.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows.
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
// ... of the item classes and the string.
const unsigned long& CHashedItem::GetKey() const { return *reinterpret_cast<const unsigned long*>(this); }
const unsigned long& CHashedItem::GetHash() const { return *reinterpret_cast<const unsigned long*>(this); }
void CHashedItem::Validate() { }
unsigned long CHashedItem::GetKeyType() { return 0; }
CItemTable* CHashedItem::GetTable() { return 0; }
void CHashedItem::Attach(CItemDispatcher*) { }
void CHashedItem::Detach(CItemDispatcher*) { }
static int g_strings; static void* g_seen;
CString::~CString() { ++g_strings; g_seen = this; }
static long g_rootName[1];
const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(g_rootName); }
struct SNamed : CItem {                                 // an item with every slot, to have an object that is no CItem alone
    virtual const unsigned long& GetKey() const { return *reinterpret_cast<const unsigned long*>(this); } virtual const unsigned long& GetHash() const { return *reinterpret_cast<const unsigned long*>(this); } virtual const CString& GetName() { return *reinterpret_cast<const CString*>(this); }
    virtual void Validate() { } virtual unsigned long GetKeyType() { return 0; } virtual CItemTable* GetTable() { return 0; }
    virtual void Attach(CItemDispatcher*) { } virtual void Detach(CItemDispatcher*) { }
};
struct STable : CItemTable {                            // a table with every slot, to have an object that is no CItemTable alone
    virtual unsigned long GetType() { return 0; } virtual long GetMaxRowCount() { return 7; } virtual long Insert(unsigned long, CTableEntry*) { return 0; }
    virtual unsigned long GetColumnCount(unsigned long) { return 0; } virtual unsigned long GetRowCount() { return 0; } virtual CTableEntry* GetAt(unsigned long, unsigned long) { return 0; }
    virtual CTableEntry* GetByIndex(unsigned long) { return 0; } virtual void Remove(unsigned long, unsigned long) { }
};
#define CHECK(x) if (!(x)) { std::printf("00c202f0 FAIL: %s\n", #x); return 1; }
int main()
{
    long i[1], t[1]; CItem* item = new (i) SNamed; item->CItem::~CItem(); CItemTable* table = new (t) STable; table->CItemTable::~CItemTable();
    long m[6] = { 0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666 };
    CHECK(sizeof(CNamedItem) == 0x14);
    reinterpret_cast<CNamedItem*>(m)->CNamedItem::~CNamedItem();
    CHECK(g_strings == 1 && g_seen == &m[4]);
    CHECK(m[0] == i[0] && m[2] == t[0] && i[0] != t[0]);
    CHECK(m[1] == 0x2222 && m[3] == 0x4444 && m[4] == 0x5555 && m[5] == 0x6666);
    std::printf("00c202f0_TEST PASS\n");
    return 0;
}
