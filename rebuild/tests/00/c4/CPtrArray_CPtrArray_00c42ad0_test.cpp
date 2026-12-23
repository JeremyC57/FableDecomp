// The destructor counts down to 0 and frees the array once; without an array nothing is freed.
#include "../src/compiled/00/c4/CPtrArray_CPtrArray_00c42ad0.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
void __cdecl operator delete[](void* block) { Note(20, block, 0, 0); }
#define CHECK(x) if (!(x)) { std::printf("00c42ad0 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 6, 4, 0x4444 }; CTableRow* row = reinterpret_cast<CTableRow*>(m);
    row->CTableRow::~CTableRow();
    CHECK(m[2] == 0 && m[0] == 0 && m[1] == 6 && m[3] == 0x4444 && g_notes == 1 && Was(0, 20, data, 0, 0));
    m[0] = 0; m[2] = 0; row->CTableRow::~CTableRow(); CHECK(g_notes == 1);
    long same[3] = { 0x50, 0x50, 0x60 }; m[0] = reinterpret_cast<long>(same); m[2] = 3; row->CTableRow::~CTableRow(); CHECK(m[2] == 0 && g_notes == 2 && same[0] == 0x50);
    std::printf("00c42ad0_TEST PASS\n");
    return 0;
}
