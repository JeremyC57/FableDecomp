// ~CSingleItemTable leaves the class table of CItemTable in the object and does not clear the entry.
#include "../src/compiled/00/c1/CBase_CBase_00c1f540.cpp"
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
struct SSingle : CSingleItemTable { virtual long GetMaxRowCount() { return 9; } };
#define CHECK(x) if (!(x)) { std::printf("00c1f540 FAIL: %s\n", #x); return 1; }
int main()
{
    long r[1]; CItemTable* root = new (r) STable; root->CItemTable::~CItemTable();
    long m[3] = { 0, 0, 0x3333 }; CSingleItemTable* table = new (m) SSingle; m[1] = 0x2222; long before = m[0];
    CHECK(table->GetMaxRowCount() == 9);
    table->CSingleItemTable::~CSingleItemTable();
    CHECK(m[0] != before && m[0] == r[0] && table->GetMaxRowCount() == -71);
    CHECK(m[1] == 0x2222 && m[2] == 0x3333);
    std::printf("PASS_00c1f540\n");
    return 0;
}
