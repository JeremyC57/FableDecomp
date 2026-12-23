// The constructor sets the class table and clears the array; nothing behind the 16 bytes changes.
#include "../src/compiled/00/c3/CMember00c34b30_CMember00c34b30_00c34b30.cpp"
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
CEntryList::~CEntryList() { }
#define CHECK(x) if (!(x)) { std::printf("00c34b30 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[5] = { 0x1111, 0x2222, 0x3333, 0x4444, 0x5555 }; CItemTable* table = new (m) CEntryList;
    CHECK(static_cast<void*>(table) == m && table->GetType() == 0x51 && table->GetMaxRowCount() == -71 && m[4] == 0x5555);
    CHECK(m[1] == 0 && m[2] == 0 && m[3] == 0 && g_notes == 0);
    std::printf("00c34b30_TEST PASS\n");
    return 0;
}
