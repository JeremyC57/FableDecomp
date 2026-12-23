// RemoveAt hands the entry at the index to the Remove of the array.
#include "../src/compiled/00/c4/CUnprovenPtrList00c42b50_RemoveAt_00c42b80.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
template <class T> void CPtrArray<T>::Remove(T entry) { Note(11, this, reinterpret_cast<long>(entry), 0); --m_count; }
#define CHECK(x) if (!(x)) { std::printf("00c42b80 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 6, 4, 0x4444 }; CTableRow* row = reinterpret_cast<CTableRow*>(m);
    row->RemoveAt(2); CHECK(g_notes == 1 && Was(0, 11, m, 0x30, 0) && m[2] == 3);
    row->RemoveAt(0); CHECK(g_notes == 2 && Was(1, 11, m, 0x10, 0));
    std::printf("00c42b80_TEST PASS\n");
    return 0;
}
