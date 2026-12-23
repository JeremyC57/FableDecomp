// The funclet belongs to the constructor 0x00C34AA0, whose source it includes: the same test on that unit.
#include "../src/compiled/01/21/global_Unwind01214342_01214342.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
CTableRow::CTableRow() { Note(1, this, 0, 0); }
CTableRow::~CTableRow() { Note(5, this, reinterpret_cast<const long*>(this)[-1], 0); }
long CItemTable::GetMaxRowCount() { return -71; }
long CItemTable::GetMaxColumnCount() { return -72; }
void CItemTable::Validate() { }
long CItemTable::Find(long, unsigned long*, unsigned long*) { return 0; }
unsigned long CSingleRowTable::GetType() { return 0x51; }
long CSingleRowTable::Insert(unsigned long, CTableEntry*) { return 0; }
unsigned long CSingleRowTable::GetColumnCount(unsigned long) { return 0; }
unsigned long CSingleRowTable::GetRowCount() { return 0; }
CTableEntry* CSingleRowTable::GetAt(unsigned long, unsigned long) { return 0; }
CTableEntry* CSingleRowTable::GetByIndex(unsigned long) { return 0; }
void CSingleRowTable::Remove(unsigned long, unsigned long) { }
CSingleRowTable::~CSingleRowTable() { }
#define CHECK(x) if (!(x)) { std::printf("01214342 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[5] = { 0x1111, 0x2222, 0x3333, 0x4444, 0x5555 }; CItemTable* table = new (m) CSingleRowTable;
    CHECK(static_cast<void*>(table) == m && table->GetType() == 0x51 && table->GetMaxRowCount() == -71 && m[4] == 0x5555);
    CHECK(g_notes == 1 && Was(0, 1, m + 1, 0, 0) && m[1] == 0 && m[2] == 0 && m[3] == 0);
    std::printf("01214342_TEST PASS\n");
    return 0;
}
