// The constructor sets the class table and clears the entry; nothing behind the 8 bytes changes.
#include "../src/compiled/00/c3/CBaseIntelligentPointer_CBaseIntelligentPointer_00c35170.cpp"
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
#define CHECK(x) if (!(x)) { std::printf("00c35170 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[3] = { 0x1111, 0x2222, 0x3333 }; CItemTable* table = new (m) CSingleItemTable;
    CHECK(m[1] == 0 && m[2] == 0x3333);
    CHECK(table->GetType() == 81 && table->GetRowCount() == 84 && table->GetMaxRowCount() == -71);
    std::printf("00c35170_TEST PASS\n");
    return 0;
}
