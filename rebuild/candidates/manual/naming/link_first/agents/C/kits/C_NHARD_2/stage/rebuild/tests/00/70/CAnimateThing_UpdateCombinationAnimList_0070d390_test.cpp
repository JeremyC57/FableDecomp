// Links the row's object: CAnimateThing::UpdateCombinationAnimList. Expected: an animation that is finished fades by its step until nothing is left of it, then it is taken out and its two lists and its node go back; every other one is updated and an unfinished one with a step fades in up to 1; each change keeps the old value and the frame.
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
extern "C" void __fastcall Row(void* self, int, void* list, const void* update);
#pragma comment(linker, "/alternatename:@Row@16=?UpdateCombinationAnimList@CAnimateThing@@AAEXAAV?$list@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@ABVCAnimateThingUpdate@@@Z")
struct Item { Item *Next, *Prev; long Word; void* Alphas0; long Gap[2]; float* Alphas; char Rest[0x60]; };       // a node of the list; the offsets of the animation follow from the row
static int g_updated; static char g_update; static void* g_self; static long g_frame; static Item* g_order[8];
extern "C" { float Limit = 0.01f; }
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_Limit")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
extern "C" long __fastcall Frame() { return ++g_frame; }
#pragma comment(linker, "/alternatename:?Update@CAnimSet@@AAEXABVCAnimateThingUpdate@@@Z=@Update@12")
extern "C" void __fastcall Update(void* self, int, const void* update) { CHECK(update == &g_update); CHECK(self == (char*)g_order[g_updated] + 8); if (At<char>(self, 0x52)) At<char>(self, 0x51) |= 2; ++g_updated; }
int main()
{
    static const float steps[6] = { 0.0f, 0.005f, 0.25f, 0.5f, 2.0f, -0.5f }, values[5] = { 0.0f, 0.005f, 0.25f, 0.75f, 1.0f }; int round, i, n;
    for (round = 0; round < 600; ++round) {
        Item header; Item* items[5]; header.Next = header.Prev = &header; float step[5], value[5], old[5]; bool done[5], late[5]; int code = round * 7919; n = round % 6; if (n > 5) n = 5;
        for (i = 0; i < n; ++i) {
            code = code * 1103 + 12345 & 0x7FFFFFFF; Item* t = items[i] = (Item*)malloc(sizeof(Item)); std::memset(t, 0, sizeof *t); step[i] = steps[(code >> 8) % 6]; value[i] = values[(code >> 12) % 5]; old[i] = values[(code >> 16) % 5]; done[i] = (code >> 20 & 1) != 0; late[i] = (code >> 21 & 3) == 0;
            t->Alphas0 = code >> 24 & 1 ? malloc(8) : 0; t->Alphas = (float*)malloc(16); t->Alphas[0] = value[i]; t->Alphas[1] = old[i]; t->Alphas[2] = 9.0f; At<float>(t, 0x40) = step[i]; At<long>(t, 0x30) = -1; At<char>(t, 0x59) = done[i] ? 0x7E : 0x7D; At<char>(t, 0x5A) = late[i];
            t->Prev = header.Prev; t->Next = &header; header.Prev->Next = t; header.Prev = t;
        }
        int left = 0, frees = 0, frames = 0; bool kept[5];
        for (i = 0; i < n; ++i) { kept[i] = !done[i] || step[i] > Limit && value[i] > Limit; if (kept[i]) g_order[left++] = items[i]; else frees += 2 + (items[i]->Alphas0 != 0); }
        void* list = &header; long before = g_frame; g_updated = g_frees = 0; Row(0, 0, &list, &g_update); CHECK(g_updated == left); CHECK(g_frees == frees);
        Item* t = header.Next; Item* prev = &header;
        for (i = 0; i < n; ++i) if (kept[i]) {
            CHECK(t == items[i] && t->Prev == prev); prev = t; t = t->Next; bool fades = done[i], rises = !done[i] && !late[i] && step[i] > Limit; float want = value[i] + (fades ? -step[i] : step[i]); if (want < 0.0f) want = 0.0f; if (want > 1.0f) want = 1.0f;
            if (fades || rises) { ++frames; float d = items[i]->Alphas[0] - want; CHECK(d < 1e-6f && d > -1e-6f); CHECK(items[i]->Alphas[1] == value[i]); CHECK(At<long>(items[i], 0x30) > before && At<long>(items[i], 0x30) <= g_frame); }
            else { CHECK(items[i]->Alphas[0] == value[i] && items[i]->Alphas[1] == old[i]); CHECK(At<long>(items[i], 0x30) == -1); } CHECK(items[i]->Alphas[2] == 9.0f);
        }
        CHECK(t == &header && header.Prev == prev); CHECK(g_frame == before + frames);
        for (i = 0; i < n; ++i) if (kept[i]) { free(items[i]->Alphas0); free(items[i]->Alphas); free(items[i]); } Reset();
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0070d390_TEST PASS\n");
    return 0;
}
