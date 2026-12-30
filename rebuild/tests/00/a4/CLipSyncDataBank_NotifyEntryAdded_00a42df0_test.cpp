// Links the row's object: CLipSyncDataBank::NotifyEntryAdded(uid, index, data). Expected: the table of the entries grows until it holds the index; the entry keeps the length that stands at the start of the data; then the base class hears of the entry.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees; static bool g_full;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_full) return 0; int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; for (size_t i = 0; i < size; ++i) p[i] = (char)0xCD; return p;
    }
    std::exit(3); return 0;
}
static int Find(const void* p) { int at = (int)((const char*)p - g_arena); return at >= 0 && at < 4096 * 256 && at % 256 == 0 && g_slots[at / 256] > 0 ? at / 256 : -1; }
static bool Live(const void* p) { return Find(p) >= 0; }
static size_t Size(const void* p) { int i = Find(p); return i < 0 ? 0 : g_sizes[i]; }
extern "C" void __cdecl free(void* p)
{
    if (!p) return; int i = Find(p), k; CHECK(i >= 0); if (i < 0) return; std::memcpy(g_last, p, 256); int slots = g_slots[i]; for (k = 0; k < slots; ++k) g_slots[i + k] = 0; ++g_frees; std::memset(p, 0xDD, 256 * slots);
}
void* __cdecl operator new(size_t size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
void* __cdecl operator new[](size_t size) { return malloc(size); }
void __cdecl operator delete[](void* p) { free(p); }
static int LiveBlocks() { int n = 0; for (int i = 0; i < 4096; ++i) n += g_slots[i] > 0; return n; }
static void Reset() { g_mallocs = g_frees = 0; }
struct Counted { void** Table; long Refs; }; static Counted g_counted[8]; static int g_deleted[8];
extern "C" void __fastcall DeleteData(void* self) { ++g_deleted[(Counted*)self - g_counted]; } static void* g_table[2] = { 0, (void*)DeleteData };
struct Entry { Counted* Data; float Length; }; struct Vector { Entry *Start, *Finish, *End; };
static char g_bank[0x180];
static void Make(int size, int capacity) { Vector& v = At<Vector>(g_bank, 0x164); v.Start = capacity ? (Entry*)malloc(capacity * sizeof(Entry)) : 0; v.Finish = v.Start + size; v.End = v.Start + capacity; for (int i = 0; i < size; ++i) { v.Start[i].Data = i & 1 ? &g_counted[i] : 0; g_counted[i].Table = g_table; g_counted[i].Refs = 1; g_deleted[i] = 0; v.Start[i].Length = 0.5f + i; } }
extern "C" void __fastcall Row(void* self, int, unsigned long uid, unsigned long index, const void* data);
#pragma comment(linker, "/alternatename:@Row@20=?NotifyEntryAdded@CLipSyncDataBank@@MAEXKKABV?$CArray@D@@@Z")
static int g_base; static const void* g_data; static unsigned long g_index;
#pragma comment(linker, "/alternatename:?NotifyEntryAdded@CBankFile@@MAEXKKABV?$CArray@D@@@Z=@Base@20")
extern "C" void __fastcall Base(void* self, int, unsigned long uid, unsigned long index, const void* data) { ++g_base; CHECK(self == g_bank && uid == 0x80000001u && index == g_index && data == g_data); }
int main()
{
    int size, capacity, n, i, start = LiveBlocks(); Vector& v = At<Vector>(g_bank, 0x164); float bytes[3] = { 12.25f, 7.0f, 8.0f };
    for (capacity = 0; capacity < 6; ++capacity) for (size = 0; size <= capacity; ++size) for (n = 0; n < 16; ++n) {
        std::memset(g_bank, 0x44, sizeof g_bank); Make(size, capacity); char* data[3]; bool empty = n >= 8; int index = n % 8; data[0] = empty ? 0 : (char*)bytes; data[1] = data[2] = empty ? 0 : (char*)bytes + 4 + index; g_data = data; g_index = index; g_base = 0;
        Row(g_bank, 0, 0x80000001u, index, data); CHECK(g_base == 1); int now = index < size ? size : index + 1; CHECK(v.Finish - v.Start == now && v.End - v.Finish >= 0);
        for (i = 0; i < now; ++i) CHECK(v.Start[i].Data == (i < size && i & 1 ? &g_counted[i] : 0) && v.Start[i].Length == (i == index ? empty ? 0.0f : 12.25f : i < size ? 0.5f + i : 0.0f)); for (i = 0; i < 0x180; ++i) if (i < 0x164 || i >= 0x170) CHECK(g_bank[i] == 0x44);
        for (i = 0; i < size; ++i) CHECK(g_counted[i].Refs == (i & 1 && i >= now ? 0 : 1) && g_deleted[i] == (i & 1 && i >= now));
        free(v.Start); CHECK(LiveBlocks() == start);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a42df0_TEST PASS\n");
    return 0;
}
