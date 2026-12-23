// The deleting helper of a row: the destructor, then the memory; a null row is left alone.
#include "../src/compiled/00/c3/CLandscapeBackgroundPatch_vectordeletingdestructor_00c34cd0.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
CTableRow::~CTableRow() { Note(5, this, reinterpret_cast<const long*>(this)[-1], 0); }
void operator delete(void* block) { Note(21, block, 0, 0); }
#define CHECK(x) if (!(x)) { std::printf("00c34cd0 FAIL: %s\n", #x); return 1; }
int main()
{
    long m[4] = { 0x1111, 0, 0, 0 }; CTableRow* row = reinterpret_cast<CTableRow*>(m + 1);
    DeleteRow(row); CHECK(g_notes == 2 && Was(0, 5, row, 0x1111, 0) && Was(1, 21, row, 0, 0));
    DeleteRow(0); CHECK(g_notes == 2);
    std::printf("PASS_00c34cd0\n");
    return 0;
}
