// Links the row's object: CVectorMap<unsigned long, CDefClassBase::CSubDefInfo>::Insert(key, value). The pair goes behind the last one (a full vector grows to twice its size and frees the old block), the others stay, the map is marked as changed;
// a place at address 0 takes no pair.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Pair { unsigned long Key, Value[2]; };
struct Map { Pair *first, *last, *end; unsigned char Sorted, Changed, Rest[2]; long After; };
extern "C" void __fastcall Row(Map* self, int, const unsigned long* key, const unsigned long* value);
#pragma comment(linker, "/alternatename:@Row@16=?Insert@?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@QAEXABKABVCSubDefInfo@CDefClassBase@@@Z")
int main()
{
    int n, room, i, k;
    for (n = 0; n < 7; ++n) for (room = 0; room < 3; ++room) {
        NewHeap(); Map m; std::memset(&m, 0x5A, sizeof(m)); unsigned long key = 0x80000000 + n, value[2] = { 0x1234, 0xFFFFFFF0 };
        m.first = n + room ? (Pair*)malloc((n + room) * sizeof(Pair)) : 0; m.last = m.first + n; m.end = m.last + room; Pair* was = m.first;
        for (i = 0; i < n; ++i) { m.first[i].Key = i * 5; for (k = 0; k < 2; ++k) m.first[i].Value[k] = 100 * i + k; }
        Row(&m, 0, &key, value); CHECK(m.last == m.first + n + 1 && m.Changed == 1 && m.Sorted == 0x5A && m.Rest[0] == 0x5A && m.After == 0x5A5A5A5A);
        CHECK(m.first[n].Key == key); for (k = 0; k < 2; ++k) CHECK(m.first[n].Value[k] == value[k]); for (i = 0; i < n; ++i) { CHECK(m.first[i].Key == (unsigned)i * 5); for (k = 0; k < 2; ++k) CHECK(m.first[i].Value[k] == (unsigned)(100 * i + k)); }
        if (room) CHECK(m.first == was && m.end == was + n + room); else CHECK(m.end == m.first + (n ? 2 * n : 1) && SizeOf(m.first) == (size_t)((char*)m.end - (char*)m.first) && SizeOf(was) == 0);
        CHECK(Live() == 1 && g_wrong == 0);
    }
    { Map m; unsigned long key = 1, value[2] = { 2, 3 }; m.first = m.last = 0; m.end = (Pair*)960; m.Changed = 0; Row(&m, 0, &key, value); CHECK(m.last == (Pair*)sizeof(Pair) && m.Changed == 1); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009b7930_TEST PASS\n");
    return 0;
}
