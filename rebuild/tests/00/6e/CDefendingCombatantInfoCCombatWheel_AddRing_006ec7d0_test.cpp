// Links the row's object: CDefendingCombatantInfo::CCombatWheel::AddRing: a ring with the number of the rings before it goes to the end of the vector; of the ring that was made for it every prong is destroyed and the list given back. Expected for 1 to 12 rings: the result is the last ring, the old rings stay as they are.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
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
extern "C" void* __fastcall Row(void* self, int, const void* def);
#pragma comment(linker, "/alternatename:@Row@12=?AddRing@CCombatWheel@CDefendingCombatantInfo@@QAEAAVCCombatRing@2@ABVCCombatTypeDef@@@Z")
struct Prong { long Data[5]; long Pointer[2]; };                      // 0x1C bytes, the intelligent pointer at +0x14
struct Ring { long Number; const void* Def; long Data[2]; Prong *First, *Last, *End; };
struct Wheel { Ring *First, *Last, *End; };
static Prong* g_made; static int g_prongs, g_dropped;
#pragma comment(linker, "/alternatename:??0CCombatRing@CDefendingCombatantInfo@@QAE@JABVCCombatTypeDef@@@Z=@Construct@16")
extern "C" void* __fastcall Construct(Ring* self, int, long number, const void* def)
{ self->First = g_made = g_prongs ? (Prong*)malloc(5 * sizeof(Prong)) : 0; self->Last = self->First + g_prongs; self->End = self->First + (g_prongs ? 5 : 0); self->Number = number; self->Def = def; self->Data[0] = 3 * number; self->Data[1] = 5 * number; return self; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
extern "C" void __fastcall DropPointer(void* self) { CHECK(self == g_made[g_dropped].Pointer); ++g_dropped; }
#pragma comment(linker, "/alternatename:??0?$vector@VCProng@CDefendingCombatantInfo@@V?$allocator@VCProng@CDefendingCombatantInfo@@@std@@@std@@QAE@ABV01@@Z=@CopyList@12")
extern "C" void* __fastcall CopyList(void** self, int, void* const* from) { CHECK(from[0] == g_made); self[0] = self[1] = self[2] = (void*)(0x5000 + g_prongs); return self; }
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCombatRing@CDefendingCombatantInfo@@V?$allocator@VCCombatRing@CDefendingCombatantInfo@@@std@@@std@@IAEXPAVCCombatRing@CDefendingCombatantInfo@@ABV34@ABU__false_type@2@I_N@Z=@Grow@28")
extern "C" void __fastcall Grow(Wheel* self, int, Ring* place, const Ring* ring, const void* tag, unsigned count, bool at_end)
{
    CHECK(place == self->Last && self->Last == self->End && count == 1 && at_end); int n = self->Last - self->First, room = n ? 2 * n : 1; Ring* rings = (Ring*)malloc(room * sizeof(Ring));
    if (n) std::memcpy(rings, self->First, n * sizeof(Ring)); rings[n] = *ring; CopyList((void**)&rings[n].First, 0, (void* const*)&ring->First); free(self->First); --g_frees; if (!n) ++g_frees; self->First = rings; self->Last = rings + n + 1; self->End = rings + room;
}
int main()
{
    Wheel wheel; static char defs[16]; int i, n; std::memset(&wheel, 0, sizeof wheel);
    for (n = 1; n <= 12; ++n) {
        g_prongs = n % 4; g_dropped = 0; g_frees = 0; Ring* r = (Ring*)Row(&wheel, 0, defs + n);
        CHECK(g_dropped == g_prongs); CHECK(g_frees == (g_prongs != 0)); CHECK(!Live(g_made)); CHECK(wheel.Last - wheel.First == n); CHECK(wheel.Last <= wheel.End); CHECK(r == wheel.Last - 1);
        for (i = 0; i < n; ++i) { r = wheel.First + i; CHECK(r->Number == i && r->Def == defs + i + 1 && r->Data[0] == 3 * i && r->Data[1] == 5 * i); CHECK((long)r->First == 0x5000 + (i + 1) % 4); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006ec7d0_TEST PASS\n");
    return 0;
}
