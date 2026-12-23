// The destructor destroys and frees the rows from the last one on, skips a null row, frees the array and leaves the root table.
#include "../src/compiled/00/c3/CRowTable_CRowTable_00c34e60.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
CTableRow::~CTableRow() { Note(5, this, reinterpret_cast<const long*>(this)[-1], 0); }
void __cdecl operator delete[](void* block) { Note(20, block, 0, 0); }
void operator delete(void* block) { Note(21, block, 0, 0); }
long CItemTable::GetMaxRowCount() { return -71; }
long CItemTable::GetMaxColumnCount() { return -72; }
void CItemTable::Validate() { }
long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
unsigned long CRowTable::GetType() { return 0x51; }
long CRowTable::Insert(unsigned long, CTableEntry*) { return 0; }
unsigned long CRowTable::GetColumnCount(unsigned long) { return 0; }
unsigned long CRowTable::GetRowCount() { return 0; }
CTableEntry* CRowTable::GetAt(unsigned long, unsigned long) { return 0; }
CTableEntry* CRowTable::GetByIndex(unsigned long) { return 0; }
void CRowTable::Remove(unsigned long, unsigned long) { }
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
#define CHECK(x) if (!(x)) { std::printf("00c34e60 FAIL: %s\n", #x); return 1; }
int main()
{
    long root[4]; CItemTable* base = new (root) STable; base->CItemTable::~CItemTable();
    long pool[8] = { 0 }; long data[3] = { reinterpret_cast<long>(pool + 1), 0, reinterpret_cast<long>(pool + 5) }; long m[5] = { 0, reinterpret_cast<long>(data), 5, 3, 0x5555 };
    CRowTable* table = reinterpret_cast<CRowTable*>(m); pool[0] = 0x2222; pool[4] = 0x3333;
    table->CRowTable::~CRowTable();
    CHECK(g_notes == 5 && Was(0, 5, pool + 5, 0x3333, 0) && Was(1, 21, pool + 5, 0, 0) && Was(2, 5, pool + 1, 0x2222, 0) && Was(3, 21, pool + 1, 0, 0) && Was(4, 20, data, 0, 0));
    CHECK(m[0] == root[0] && m[1] == 0 && m[2] == 5 && m[3] == 0 && m[4] == 0x5555);
    std::printf("00c34e60_TEST PASS\n");
    return 0;
}
