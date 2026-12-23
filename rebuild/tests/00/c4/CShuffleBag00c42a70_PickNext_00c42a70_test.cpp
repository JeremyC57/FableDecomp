// PickNext exchanges a random later entry with the first one and answers it; one entry needs no random number.
#include "../src/compiled/00/c4/CShuffleBag00c42a70_PickNext_00c42a70.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
static unsigned long g_random;
unsigned long __fastcall RandomBelow_00c42a70(unsigned long n) { Note(40, 0, n, 0); return g_random; }
#define CHECK(x) if (!(x)) { std::printf("00c42a70 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 6, 4, 0x4444 }; CTableRow* row = reinterpret_cast<CTableRow*>(m);
    g_random = 1; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x30) && Was(0, 40, 0, 3, 0) && g_notes == 1);
    CHECK(data[0] == 0x30 && data[1] == 0x20 && data[2] == 0x10 && data[3] == 0x40);
    g_random = 2; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x40) && data[0] == 0x40 && data[3] == 0x30);
    m[2] = 2; g_random = 0; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x20) && Was(2, 40, 0, 1, 0));
    m[2] = 1; CHECK(row->PickNext() == reinterpret_cast<CTableEntry*>(0x20) && g_notes == 3 && data[0] == 0x20 && data[1] == 0x40);
    CHECK(m[1] == 6 && m[2] == 1 && m[3] == 0x4444);
    std::printf("00c42a70_TEST PASS\n");
    return 0;
}
