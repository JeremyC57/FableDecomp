// Links the row's object: CArray<pair<CCharString, CSymbolInfo>>::DeallocateUnusedMemory(). Expected: an array with free places gets a block that just holds its pairs (none when it is empty), the old pairs and the old block go; a full array stays as it is.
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
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; std::memset(p, 0xCD, 256 * need); return p;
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
struct Str { unsigned long Id; };                                    // a string: a number while it lives
static int g_alive, g_copies; static bool Good(const Str* s) { return s->Id - 0x51000000u < 0x10000u; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
extern "C" void* __fastcall CopyString(Str* self, int, const Str* from) { CHECK(Good(from) && !Good(self)); self->Id = from->Id; ++g_alive; ++g_copies; return self; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
extern "C" void __fastcall EndString(Str* self) { CHECK(Good(self)); self->Id = 0xDEAD; --g_alive; }
struct Symbol { Str Key, File, Text; long Value; };                    // pair<CCharString, CSymbolMap::CSymbolInfo>
static void Fill(Symbol& s, int i) { s.Key.Id = 0x51000000u + 4 * i; s.File.Id = s.Key.Id + 1; s.Text.Id = s.Key.Id + 2; s.Value = 1000 - i; g_alive += 3; }
static bool Is(const Symbol& s, int i) { return s.Key.Id == 0x51000000u + 4 * i && s.File.Id == s.Key.Id + 1 && s.Text.Id == s.Key.Id + 2 && s.Value == 1000 - i; }
struct Vector { Symbol *Start, *Finish, *End; };
static void Make(Vector& v, int size, int capacity) { v.Start = capacity ? (Symbol*)malloc(capacity * sizeof(Symbol)) : 0; v.Finish = v.Start + size; v.End = v.Start + capacity; for (int i = 0; i < size; ++i) Fill(v.Start[i], i); }
static Vector* g_array; static int g_emptied;
#pragma comment(linker, "/alternatename:?DeallocateMemory@?$CArray@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@@QAEXXZ=@Empty@4")
extern "C" void __fastcall Empty(Vector* self) { CHECK(self == g_array && self->End > self->Start); ++g_emptied; for (Symbol* s = self->Start; s != self->Finish; ++s) { EndString(&s->Key); EndString(&s->File); EndString(&s->Text); } free(self->Start); self->Start = self->Finish = self->End = 0; }
extern "C" void __fastcall Row(Vector* self);
#pragma comment(linker, "/alternatename:@Row@4=?DeallocateUnusedMemory@?$CArray@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@@QAEXXZ")
int main()
{
    int size, capacity, i, start = LiveBlocks();
    for (capacity = 0; capacity < 8; ++capacity) for (size = 0; size <= capacity; ++size) {
        Vector v; g_alive = 0; Make(v, size, capacity); Symbol* old = v.Start; Reset(); g_copies = g_emptied = 0; g_array = &v; Row(&v); CHECK(g_emptied == (size != capacity));
        if (size == capacity) CHECK(v.Start == old && g_mallocs == 0 && g_frees == 0 && g_copies == 0); else { CHECK(v.Start != old && (size ? Live(v.Start) && Size(v.Start) == size * 16u : v.Start == 0)); CHECK(g_frees == g_mallocs + (size == 0)); CHECK(g_copies == 3 * size); }
        CHECK(v.Finish == v.Start + size && v.End == v.Finish && g_alive == 3 * size); for (i = 0; i < size; ++i) CHECK(Is(v.Start[i], i)); free(v.Start); CHECK(LiveBlocks() == start);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009e7c70_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")
