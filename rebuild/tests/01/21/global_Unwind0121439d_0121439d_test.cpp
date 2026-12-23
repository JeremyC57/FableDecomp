// The funclet frees the new row of CRowTable::Insert 0x00C34F30, whose source it includes: the same test on that unit.
#include "../src/compiled/01/21/global_Unwind0121439d_0121439d.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
CTableRow::CTableRow() { Note(1, this, 0, 0); }
CTableRow::~CTableRow() { Note(5, this, reinterpret_cast<const long*>(this)[-1], 0); }
void CTableRow::Add(CTableEntry* entry) { Note(6, this, reinterpret_cast<long>(entry), 0); }
template <class T> void CPtrArray<T>::Grow(unsigned long extra) { Note(10, this, extra, 0); m_capacity += extra; }
#define CHECK(x) if (!(x)) { std::printf("0121439d FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CRowTable* table = reinterpret_cast<CRowTable*>(m);
    CTableEntry* entry = reinterpret_cast<CTableEntry*>(0x99); m[3] = 2;
    CHECK(table->CRowTable::Insert(1, entry) == 0 && g_notes == 1 && Was(0, 6, reinterpret_cast<void*>(0x20), 0x99, 0) && m[3] == 2);
    CHECK(table->CRowTable::Insert(2, entry) == 0 && m[3] == 3 && g_notes == 3 && data[3] == 0x40);
    CHECK(Was(1, 1, reinterpret_cast<void*>(data[2]), 0, 0) && Was(2, 6, reinterpret_cast<void*>(data[2]), 0x99, 0));
    m[2] = 3; CHECK(table->CRowTable::Insert(50, entry) == 0 && m[3] == 4 && m[2] == 4 && g_notes == 6 && Was(5, 10, m + 1, 1, 0) && Was(4, 6, reinterpret_cast<void*>(data[3]), 0x99, 0));
    std::printf("0121439d_TEST PASS\n");
    return 0;
}
