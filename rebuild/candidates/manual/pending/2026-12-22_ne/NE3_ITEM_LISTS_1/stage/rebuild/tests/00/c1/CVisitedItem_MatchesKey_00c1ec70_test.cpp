// Behaviour test for 0x00C1EC70: ReleaseBank takes every entry of the bank out of the table and answers how many there were. It runs the row's own code.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include "../src/compiled/00/c1/CVisitedItem_MatchesKey_00c1ec70.cpp"
struct CGridTable : public CItemTable {      // rows of different lengths; entries are numbers
    unsigned long g[4][4], n[4], rows; char log[128]; long asked;
    virtual unsigned long GetType() { return 0; }  virtual long Insert(unsigned long, CTableEntry*) { return 0; }  virtual unsigned long GetColumnCount(unsigned long row) { return n[row]; }
    virtual unsigned long GetRowCount() { return rows; }  virtual CTableEntry* GetAt(unsigned long row, unsigned long column) { return reinterpret_cast<CTableEntry*>(g[row][column]); }
    virtual CTableEntry* GetByIndex(unsigned long) { return 0; }
    virtual void Remove(unsigned long row, unsigned long column) { char s[16]; std::sprintf(s, "%lu,%lu ", row, column); std::strcat(log, s); g[row][column] = 0; }
    virtual long Find(long key, unsigned long* pRow, unsigned long* pColumn)
    {
        asked = key;
        for (*pRow = 0; *pRow < rows; ++*pRow) for (*pColumn = 0; *pColumn < n[*pRow]; ++*pColumn) if ((long)g[*pRow][*pColumn] == key) return 1;
        return 0;
    }
};
static CGridTable g_table;
struct SItem : public CItem {
    virtual const unsigned long& GetKey() const { return g_table.rows; }  virtual const unsigned long& GetHash() const { return g_table.rows; }  virtual void Validate() { }  virtual unsigned long GetKeyType() { return 0; }
    virtual CItemTable* GetTable() { return &g_table; }  virtual void Attach(CItemDispatcher*) { }  virtual void Detach(CItemDispatcher*) { }
};
long CItemTable::GetMaxRowCount() { return 0; }  long CItemTable::GetMaxColumnCount() { return 0; }  void CItemTable::Validate() { }  long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
const CString& CItem::GetName() { return *reinterpret_cast<const CString*>(this); }
static void Fill() { g_table.rows = 3; g_table.n[0] = 2; g_table.n[1] = 0; g_table.n[2] = 3; g_table.g[0][0] = 7; g_table.g[0][1] = 8; g_table.g[2][0] = 9; g_table.g[2][1] = 7; g_table.g[2][2] = 7; g_table.log[0] = 0; }
static int Check()
{
    static SItem item; Fill();
    if (item.ReleaseBank(reinterpret_cast<CStreamSoundBank*>(7)) != 3) return 1;
    if (std::strcmp(g_table.log, "0,0 2,1 2,2 ") || g_table.asked != 7) return 2;
    if (item.ReleaseBank(reinterpret_cast<CStreamSoundBank*>(7)) != 0 || std::strlen(g_table.log) != 12) return 3;
    if (item.ReleaseBank(reinterpret_cast<CStreamSoundBank*>(9)) != 1 || g_table.g[0][1] != 8) return 4;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c1ec70 FAIL step %d\n", step); return 1; }
    std::printf("00c1ec70_TEST PASS\n");
    return 0;
}
