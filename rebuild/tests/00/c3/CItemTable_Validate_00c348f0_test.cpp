// Validate asks for the counts of every row and touches no entry.
#include "../src/compiled/00/c3/CItemTable_Validate_00c348f0.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
long CItemTable::GetMaxRowCount() { return -71; }
long CItemTable::GetMaxColumnCount() { return -72; }
long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
static const unsigned long g_columns[3] = { 2, 0, 1 };
struct STable : CItemTable {                            // three rows with 2, 0 and 1 entries
    long m_rowCalls, m_columnCalls, m_atCalls;
    STable() : m_rowCalls(0), m_columnCalls(0), m_atCalls(0) { }
    virtual unsigned long GetType() { return 0; }
    virtual long Insert(unsigned long row, CTableEntry* entry) { Note(30, this, row, reinterpret_cast<long>(entry)); return 0; }
    virtual unsigned long GetColumnCount(unsigned long row) { ++m_columnCalls; return g_columns[row]; }
    virtual unsigned long GetRowCount() { ++m_rowCalls; return 3; }
    virtual CTableEntry* GetAt(unsigned long row, unsigned long column) { ++m_atCalls; return Entry(row, column); }
    virtual CTableEntry* GetByIndex(unsigned long) { return 0; }
    virtual void Remove(unsigned long, unsigned long) { Note(31, this, 0, 0); }
    static CTableEntry* Entry(unsigned long row, unsigned long column);
};
CTableEntry* STable::Entry(unsigned long row, unsigned long column) { return reinterpret_cast<CTableEntry*>(0x100 + row * 16 + column); }
#define CHECK(x) if (!(x)) { std::printf("00c348f0 FAIL: %s\n", #x); return 1; }
int main()
{
    STable table; table.CItemTable::Validate();
    CHECK(table.m_rowCalls == 4 && table.m_columnCalls == 6 && table.m_atCalls == 0 && g_notes == 0);
    std::printf("00c348f0_TEST PASS\n");
    return 0;
}
