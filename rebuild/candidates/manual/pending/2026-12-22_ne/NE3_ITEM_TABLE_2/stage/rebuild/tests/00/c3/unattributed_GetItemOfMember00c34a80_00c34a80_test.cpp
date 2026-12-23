// GetByIndex answers the next pick of the row at +4.
#include "../src/compiled/00/c3/unattributed_GetItemOfMember00c34a80_00c34a80.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
CTableEntry* CTableRow::PickNext() { Note(2, this, 0, 0); return reinterpret_cast<CTableEntry*>(0x770); }
#define CHECK(x) if (!(x)) { std::printf("00c34a80 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CSingleRowTable* table = reinterpret_cast<CSingleRowTable*>(m);
    CHECK(table->CSingleRowTable::GetByIndex(9) == reinterpret_cast<CTableEntry*>(0x770) && g_notes == 1 && Was(0, 2, m + 1, 0, 0));
    CHECK(m[0] == 0x1111 && m[1] == reinterpret_cast<long>(data) && m[2] == 5 && m[3] == 4 && m[4] == 0x5555);
    std::printf("00c34a80_TEST PASS\n");
    return 0;
}
