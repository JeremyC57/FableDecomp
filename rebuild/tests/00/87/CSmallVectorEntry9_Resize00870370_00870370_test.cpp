// Behaviour test for 0x00870370 CSmallVector<CThingComponentSet::CEntry, 8>::resize(long n, const CEntry& fill), linked with the row's object (the test only
// declares the function): a new array of n nine-byte entries, each default constructed, takes the old entries as far as they fit and copies of the fill
// entry behind them; then the old array is freed. n <= 0 frees the array and leaves an empty vector. The size is a signed byte at +4.
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[64]; static int g_n = 0; static size_t g_newSize = 0; static void* g_deleted = 0; static int g_constructed = 0;
static void Log(char c) { if (g_n < 63) { g_log[g_n++] = c; g_log[g_n] = 0; } }
class CThingComponentSet { public: class CEntry { public: unsigned char Data[9]; CEntry(); }; };
typedef CThingComponentSet::CEntry CEntry;
CEntry::CEntry() { memset(Data, 0xFF, 4); memset(Data + 4, 0, 5); ++g_constructed; }                                          // 0x008702D0
template <class T, long N> class CSmallVector { public: T* Start; signed char Size; unsigned char Pad[3]; void resize(long n, const T& fill); };
static unsigned char g_heap[2][2048]; static int g_block = 0;
void* __cdecl operator new[](size_t n) { Log('N'); g_newSize = n; g_block ^= 1; memset(g_heap[g_block], 0xCD, sizeof(g_heap[0])); return g_heap[g_block] + 16; }
void __cdecl operator delete[](void* p) { Log('F'); g_deleted = p; }                                                            // nothing is released
static void Begin() { g_log[0] = 0; g_n = 0; g_newSize = 0; g_deleted = (void*)1; g_constructed = 0; }
static CEntry Entry(int v) { CEntry e; for (int i = 0; i < 9; ++i) e.Data[i] = (unsigned char)(v * 16 + i); return e; }
static bool Is(const CEntry& e, int v) { CEntry w = Entry(v); return memcmp(&e, &w, 9) == 0; }
static bool Guarded(int n) { for (int i = 0; i < 16; ++i) if (g_heap[g_block][i] != 0xCD || g_heap[g_block][16 + n * 9 + i] != 0xCD) return false; return true; }
int main()
{
    CSmallVector<CEntry, 8> v; int i; void* old;
    v.Start = 0; v.Size = 0; memset(v.Pad, 0x5A, 3);
    CEntry one = Entry(1), two = Entry(2), three = Entry(3);
    Begin(); v.resize(3, one);
    CHECK(strcmp(g_log, "NF") == 0 && g_newSize == 27 && g_deleted == 0 && g_constructed == 3);
    CHECK(v.Size == 3 && (unsigned char*)v.Start == g_heap[g_block] + 16 && Guarded(3) && sizeof(CEntry) == 9);
    for (i = 0; i < 3; ++i) CHECK(Is(v.Start[i], 1));
    v.Start[0] = Entry(4); v.Start[2] = Entry(6);
    Begin(); old = v.Start; v.resize(5, two);                                  // grows
    CHECK(strcmp(g_log, "NF") == 0 && g_newSize == 45 && g_deleted == old && g_constructed == 5 && v.Size == 5 && Guarded(5));
    CHECK(Is(v.Start[0], 4) && Is(v.Start[1], 1) && Is(v.Start[2], 6) && Is(v.Start[3], 2) && Is(v.Start[4], 2));
    Begin(); old = v.Start; v.resize(5, three);                                // the same size: a new array, no fill
    CHECK(strcmp(g_log, "NF") == 0 && g_deleted == old && v.Size == 5 && v.Start != old && Guarded(5));
    CHECK(Is(v.Start[0], 4) && Is(v.Start[2], 6) && Is(v.Start[4], 2));
    Begin(); old = v.Start; v.resize(7, v.Start[2]);                           // the fill entry stands in the old array
    CHECK(g_deleted == old && v.Size == 7 && Is(v.Start[4], 2) && Is(v.Start[5], 6) && Is(v.Start[6], 6) && Guarded(7));
    Begin(); old = v.Start; v.resize(2, three);                                // shrinks
    CHECK(strcmp(g_log, "NF") == 0 && g_newSize == 18 && g_deleted == old && v.Size == 2 && Is(v.Start[0], 4) && Is(v.Start[1], 1) && Guarded(2));
    Begin(); old = v.Start; v.resize(3, two);                                  // grows by one
    CHECK(strcmp(g_log, "NF") == 0 && g_deleted == old && v.Size == 3 && Is(v.Start[0], 4) && Is(v.Start[1], 1) && Is(v.Start[2], 2) && Guarded(3));
    Begin(); v.resize(130, three);                                             // the size byte is signed
    CHECK(g_newSize == 1170 && v.Size == (signed char)130 && Is(v.Start[1], 1) && Is(v.Start[2], 2) && Is(v.Start[3], 3) && Is(v.Start[129], 3) && Guarded(130));
    v.Size = 2; Begin(); old = v.Start; v.resize(0, one);
    CHECK(strcmp(g_log, "F") == 0 && g_deleted == old && v.Start == 0 && v.Size == 0);
    v.Start = (CEntry*)g_heap[0]; v.Size = 1; Begin(); v.resize(-2, one);
    CHECK(strcmp(g_log, "F") == 0 && g_deleted == g_heap[0] && v.Start == 0 && v.Size == 0);
    CHECK(v.Pad[0] == 0x5A && v.Pad[1] == 0x5A && v.Pad[2] == 0x5A && Is(one, 1) && Is(two, 2) && Is(three, 3));
    puts("00870370_TEST PASS");
    return 0;
}
