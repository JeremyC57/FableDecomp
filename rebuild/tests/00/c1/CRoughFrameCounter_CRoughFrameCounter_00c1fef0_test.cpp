// ~CKeyedItem leaves the root tables of both parts behind; the key and the entry stay.
#include "../src/compiled/00/c1/CRoughFrameCounter_CRoughFrameCounter_00c1fef0.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows.
static long g_rootName[1];
const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(g_rootName); }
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
// ... of the item class, whose table a /Od build refers to.
const unsigned long& CKeyedItem::GetKey() const { return *reinterpret_cast<const unsigned long*>(this); }
const unsigned long& CKeyedItem::GetHash() const { return *reinterpret_cast<const unsigned long*>(this); }
void CKeyedItem::Validate() { }
unsigned long CKeyedItem::GetKeyType() { return 0; }
CItemTable* CKeyedItem::GetTable() { return 0; }
void CKeyedItem::Attach(CItemDispatcher*) { }
void CKeyedItem::Detach(CItemDispatcher*) { }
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
#define CHECK(x) if (!(x)) { std::printf("00c1fef0 FAIL: %s\n", #x); return 1; }
int main()
{
    long i[1], t[1]; CItem* item = new (i) SNamed; item->CItem::~CItem(); CItemTable* table = new (t) STable; table->CItemTable::~CItemTable();
    long m[4] = { 0x1111, 0x2222, 0x3333, 0x4444 };
    reinterpret_cast<CKeyedItem*>(m)->CKeyedItem::~CKeyedItem();
    CHECK(m[0] == i[0] && m[2] == t[0] && i[0] != t[0]);
    CHECK(m[1] == 0x2222 && m[3] == 0x4444);
    std::printf("OK_00c1fef0\n");
    return 0;
}
