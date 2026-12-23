// Remove hands the entry of the row to the Remove of the array; the column is not read.
#include "../src/compiled/00/c3/CVtable012b4fec_RemoveAt_00c34c80.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
template <class T> void CPtrArray<T>::Remove(T entry) { Note(11, this, reinterpret_cast<long>(entry), 0); --m_count; }
#define CHECK(x) if (!(x)) { std::printf("00c34c80 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[5] = { 0x1111, reinterpret_cast<long>(data), 5, 4, 0x5555 }; CEntryList* table = reinterpret_cast<CEntryList*>(m);
    table->CEntryList::Remove(2, 77); CHECK(g_notes == 1 && Was(0, 11, m + 1, 0x30, 0) && m[3] == 3);
    std::printf("00c34c80_TEST PASS\n");
    return 0;
}
