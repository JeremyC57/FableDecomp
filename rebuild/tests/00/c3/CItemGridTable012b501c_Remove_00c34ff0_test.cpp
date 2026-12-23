// Remove takes the column out of the row; a row left empty is removed from the table, destroyed and freed.
#include "../src/compiled/00/c3/CItemGridTable012b501c_Remove_00c34ff0.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
static unsigned long g_count;
unsigned long CTableRow::GetCount() { Note(4, this, 0, 0); return g_count; }
CTableRow::~CTableRow() { Note(5, this, reinterpret_cast<const long*>(this)[-1], 0); }
void CTableRow::RemoveAt(unsigned long index) { Note(7, this, index, 0); }
template <class T> void CPtrArray<T>::Remove(T entry) { Note(11, this, reinterpret_cast<long>(entry), 0); --m_count; }
void operator delete(void* block) { Note(21, block, 0, 0); }
#define CHECK(x) if (!(x)) { std::printf("00c34ff0 FAIL: %s\n", #x); return 1; }
int main()
{
    long pool[8] = { 0 }; long data[2] = { reinterpret_cast<long>(pool + 1), reinterpret_cast<long>(pool + 5) }; long m[4] = { 0x1111, reinterpret_cast<long>(data), 2, 2 };
    CRowTable* table = reinterpret_cast<CRowTable*>(m); void* row = pool + 5; pool[4] = 0x2222;
    g_count = 1; table->CRowTable::Remove(1, 3); CHECK(g_notes == 2 && Was(0, 7, row, 3, 0) && Was(1, 4, row, 0, 0) && m[3] == 2);
    g_notes = 0; g_count = 0; table->CRowTable::Remove(1, 0); CHECK(g_notes == 5 && Was(0, 7, row, 0, 0) && Was(2, 11, m + 1, reinterpret_cast<long>(row), 0));
    CHECK(Was(3, 5, row, 0x2222, 0) && Was(4, 21, row, 0, 0) && m[3] == 1);
    std::printf("00c34ff0_TEST PASS\n");
    return 0;
}
