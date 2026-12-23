// Only row 0 exists: -2 past it, else the entry goes to the row at +4 and the answer is 0.
#include "../src/compiled/00/c3/CVtable012b4fbc_InsertAt_00c34a10.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
void CTableRow::Add(CTableEntry* entry) { Note(6, this, reinterpret_cast<long>(entry), 0); }
#define CHECK(x) if (!(x)) { std::printf("00c34a10 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CSingleRowTable* table = reinterpret_cast<CSingleRowTable*>(m);
    CTableEntry* entry = reinterpret_cast<CTableEntry*>(0x99);
    CHECK(table->CSingleRowTable::Insert(1, entry) == -2 && table->CSingleRowTable::Insert(0xffffffff, entry) == -2 && g_notes == 0);
    CHECK(table->CSingleRowTable::Insert(0, entry) == 0 && g_notes == 1 && Was(0, 6, m + 1, 0x99, 0));
    CHECK(m[0] == 0x1111 && m[1] == reinterpret_cast<long>(data) && m[2] == 5 && m[3] == 4 && m[4] == 0x5555);
    std::printf("00c34a10_TEST PASS\n");
    return 0;
}
