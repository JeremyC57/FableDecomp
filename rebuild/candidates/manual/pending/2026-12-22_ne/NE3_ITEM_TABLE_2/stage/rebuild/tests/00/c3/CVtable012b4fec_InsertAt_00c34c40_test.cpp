// An existing row refuses with -1; past the end the entry is appended, whatever the row number.
#include "../src/compiled/00/c3/CVtable012b4fec_InsertAt_00c34c40.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
template <class T> void CPtrArray<T>::Grow(unsigned long extra) { Note(10, this, extra, 0); m_capacity += extra; }
#define CHECK(x) if (!(x)) { std::printf("00c34c40 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CEntryList* table = reinterpret_cast<CEntryList*>(m);
    CTableEntry* entry = reinterpret_cast<CTableEntry*>(0x99); m[3] = 2;
    CHECK(table->CEntryList::Insert(0, entry) == -1 && table->CEntryList::Insert(1, entry) == -1 && m[3] == 2 && data[2] == 0x30);
    CHECK(table->CEntryList::Insert(2, entry) == 0 && m[3] == 3 && data[2] == 0x99 && g_notes == 0);
    m[2] = 3; CHECK(table->CEntryList::Insert(50, entry) == 0 && m[3] == 4 && data[3] == 0x99 && m[2] == 4 && g_notes == 1 && Was(0, 10, m + 1, 1, 0));
    std::printf("00c34c40_TEST PASS\n");
    return 0;
}
