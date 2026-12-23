// Grow copies the whole old block into a larger one and frees the old one; the count stays.
#include "../src/compiled/00/c3/CUnprovenPointerArrayCUnprovenPointerElement00C34D40_Expand_00c34d40.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
void __cdecl operator delete[](void* block) { Note(20, block, 0, 0); }
static long g_block[8];
void* __cdecl operator new[](unsigned int size) { Note(22, 0, size, 0); return g_block; }
#define CHECK(x) if (!(x)) { std::printf("00c34d40 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 4, 4, 0x4444 }; CPtrArray<CTableRow*>* rows = reinterpret_cast<CPtrArray<CTableRow*>*>(m);
    m[2] = 2; g_block[4] = 0x5555; rows->Grow(3);
    CHECK(m[0] == reinterpret_cast<long>(g_block) && m[1] == 7 && m[2] == 2 && m[3] == 0x4444);
    CHECK(g_block[0] == 0x10 && g_block[1] == 0x20 && g_block[2] == 0x30 && g_block[3] == 0x40 && g_block[4] == 0x5555);
    CHECK(g_notes == 2 && Was(0, 22, 0, 28, 0) && Was(1, 20, data, 0, 0));
    m[0] = m[1] = m[2] = 0; rows->Grow(1); CHECK(m[1] == 1 && g_notes == 3 && Was(2, 22, 0, 4, 0));
    std::printf("00c34d40_TEST PASS\n");
    return 0;
}
