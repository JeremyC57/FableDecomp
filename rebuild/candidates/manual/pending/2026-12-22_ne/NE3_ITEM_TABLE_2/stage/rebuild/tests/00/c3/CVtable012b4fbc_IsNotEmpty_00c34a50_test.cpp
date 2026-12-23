// GetRowCount answers 1 with any entry, else 0.
#include "../src/compiled/00/c3/CVtable012b4fbc_IsNotEmpty_00c34a50.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
static unsigned long g_count;
unsigned long CTableRow::GetCount() { Note(4, this, 0, 0); return g_count; }
#define CHECK(x) if (!(x)) { std::printf("00c34a50 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CSingleRowTable* table = reinterpret_cast<CSingleRowTable*>(m);
    g_count = 0; CHECK(table->CSingleRowTable::GetRowCount() == 0); g_count = 1; CHECK(table->CSingleRowTable::GetRowCount() == 1); g_count = 0x80000000; CHECK(table->CSingleRowTable::GetRowCount() == 1);
    CHECK(g_notes == 3 && Was(2, 4, m + 1, 0, 0));
    CHECK(m[0] == 0x1111 && m[1] == reinterpret_cast<long>(data) && m[2] == 5 && m[3] == 4 && m[4] == 0x5555);
    std::printf("00c34a50_TEST PASS\n");
    return 0;
}
