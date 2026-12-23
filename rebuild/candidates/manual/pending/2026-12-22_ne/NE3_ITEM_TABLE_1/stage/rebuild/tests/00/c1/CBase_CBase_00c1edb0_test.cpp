// ~CItemTable puts the class table of the interface back and touches nothing else.
#include "../src/compiled/00/c1/CBase_CBase_00c1edb0.cpp"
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
#define CHECK(x) if (!(x)) { std::printf("00c1edb0 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[3] = { 0, 0x2222, 0x3333 }; CItemTable* table = new (m) STable; long before = m[0];
    CHECK(table->GetMaxRowCount() == 7);
    table->CItemTable::~CItemTable();
    CHECK(m[0] != before && table->GetMaxRowCount() == -71 && table->GetMaxColumnCount() == -72);
    CHECK(m[1] == 0x2222 && m[2] == 0x3333);
    std::printf("PASS_00c1edb0\n");
    return 0;
}
