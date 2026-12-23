// The destructor counts the entries down to 0, frees the array once and leaves the root table; the entries themselves stay.
#include "../src/compiled/00/c3/CEntryList_CEntryList_00c34b80.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
void __cdecl operator delete[](void* block) { Note(20, block, 0, 0); }
long CItemTable::GetMaxRowCount() { return -71; }
long CItemTable::GetMaxColumnCount() { return -72; }
void CItemTable::Validate() { }
long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
unsigned long CEntryList::GetType() { return 0x51; }
long CEntryList::Insert(unsigned long, CTableEntry*) { return 0; }
unsigned long CEntryList::GetColumnCount(unsigned long) { return 0; }
unsigned long CEntryList::GetRowCount() { return 0; }
CTableEntry* CEntryList::GetAt(unsigned long, unsigned long) { return 0; }
CTableEntry* CEntryList::GetByIndex(unsigned long) { return 0; }
void CEntryList::Remove(unsigned long, unsigned long) { }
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
#define CHECK(x) if (!(x)) { std::printf("00c34b80 FAIL: %s\n", #x); return 1; }
int main()
{
    long root[4]; CItemTable* base = new (root) STable; base->CItemTable::~CItemTable();
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CEntryList* table = reinterpret_cast<CEntryList*>(m);
    m[0] = 0; table->CEntryList::~CEntryList();
    CHECK(m[0] == root[0] && m[1] == 0 && m[2] == 5 && m[3] == 0 && m[4] == 0x5555 && g_notes == 1 && Was(0, 20, data, 0, 0) && data[0] == 0x10);
    m[0] = 0; m[1] = 0; table->CEntryList::~CEntryList(); CHECK(m[0] == root[0] && g_notes == 1);
    std::printf("00c34b80_TEST PASS\n");
    return 0;
}
