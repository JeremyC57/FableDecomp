// Add stores at the count and grows by one only when the array is full.
#include "../src/compiled/00/c4/CUnprovenPtrList00c42b50_Add_00c42b50.cpp"
#include <cstdio>
#include <new>
// Stand-ins for the functions of other rows: each notes who was called with what.
struct SNote { int id; const void* self; long a; long b; };
static SNote g_note[32]; static int g_notes;
static long Note(int id, const void* self, long a, long b) { if (g_notes < 32) { SNote n = { id, self, a, b }; g_note[g_notes] = n; } ++g_notes; return 0; }
static bool Was(int i, int id, const void* self, long a, long b) { return i < g_notes && g_note[i].id == id && g_note[i].self == self && g_note[i].a == a && g_note[i].b == b; }
template <class T> void CPtrArray<T>::Grow(unsigned long extra) { Note(10, this, extra, 0); m_capacity += extra; }
#define CHECK(x) if (!(x)) { std::printf("00c42b50 FAIL: %s\n", #x); return 1; }
int main()
{
    long data[4] = { 0x10, 0x20, 0x30, 0x40 }; long m[4] = { reinterpret_cast<long>(data), 6, 4, 0x4444 }; CTableRow* row = reinterpret_cast<CTableRow*>(m);
    m[2] = 2; row->Add(reinterpret_cast<CTableEntry*>(0x99)); CHECK(data[2] == 0x99 && m[2] == 3 && g_notes == 0 && data[1] == 0x20 && data[3] == 0x40);
    m[1] = 3; row->Add(reinterpret_cast<CTableEntry*>(0x77)); CHECK(data[3] == 0x77 && m[2] == 4 && m[1] == 4 && g_notes == 1 && Was(0, 10, m, 1, 0));
    std::printf("00c42b50_TEST PASS\n");
    return 0;
}
