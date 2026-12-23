// Find answers 1 with the position of the first entry whose target carries the key, else 0.
#include "../src/compiled/00/c3/CItemTable_Find_00c34930.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
long CItemTable::GetMaxRowCount() { return -71; }
long CItemTable::GetMaxColumnCount() { return -72; }
void CItemTable::Validate() { }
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
static CTableTarget g_target[3]; static CTableEntry g_entry[3];
CTableEntry* STable::Entry(unsigned long row, unsigned long column) { return &g_entry[row == 0 ? column : 2]; }
#define CHECK(x) if (!(x)) { std::printf("00c34930 FAIL: %s\n", #x); return 1; }
int main()
{
    STable table; unsigned long row = 9, column = 9; int i;
    for (i = 0; i < 3; ++i) { g_target[i].m_key = i == 0 ? 11 : 22; g_entry[i].m_pTarget = &g_target[i]; }
    CHECK(table.CItemTable::Find(22, &row, &column) == 1 && row == 0 && column == 1);
    CHECK(table.CItemTable::Find(11, &row, &column) == 1 && row == 0 && column == 0);
    g_target[1].m_key = 33;
    CHECK(table.CItemTable::Find(22, &row, &column) == 1 && row == 2 && column == 0);
    CHECK(table.CItemTable::Find(44, &row, &column) == 0 && row == 3 && column == 1);
    std::printf("00c34930_TEST PASS\n");
    return 0;
}
