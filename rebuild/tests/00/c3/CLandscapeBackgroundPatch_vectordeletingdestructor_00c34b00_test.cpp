// The deleting destructor of CSingleRowTable destroys, frees only when bit 0 of the flags is set, and returns the object.
#include "../src/compiled/00/c3/CLandscapeBackgroundPatch_vectordeletingdestructor_00c34b00.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
CTableRow::CTableRow() { Note(1, this, 0, 0); }
CTableRow::~CTableRow() { Note(5, this, reinterpret_cast<const long*>(this)[-1], 0); }
void operator delete(void* block) { Note(21, block, 0, 0); }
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
CSingleRowTable::~CSingleRowTable() { Note(50, this, 0, 0); }
struct SCall { };
static void* CallSlot(void** table, int slot, void* object, unsigned int flags)    // the deleting destructor through its slot, as the compiler calls it
{
    union { void* address; void* (SCall::*method)(unsigned int); } u; u.address = table[slot];
    return (reinterpret_cast<SCall*>(object)->*u.method)(flags);
}
#define CHECK(x) if (!(x)) { std::printf("00c34b00 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4]; int i; static const unsigned int flags[4] = { 0, 1, 2, 3 };
    for (i = 0; i < 4; ++i) {
        CItemTable* table = new (m) CSingleRowTable(static_cast<CItemEmitVftable*>(0)); void** slots = *reinterpret_cast<void***>(m); CHECK(table->GetType() == 0x51);
        g_notes = 0; CHECK(CallSlot(slots, 11, m, flags[i]) == m && Was(0, 50, m, 0, 0));
        CHECK(flags[i] & 1 ? (g_note[g_notes - 1].id == 21 && g_note[g_notes - 1].self == m) : g_note[g_notes - 1].id != 21);
    }
    std::printf("PASS_00c34b00\n");
    return 0;
}
