// Behaviour test for 0x0051C110 vector<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::_M_insert_overflow: links the row's object. The list moves to a block with room for its size plus the larger of its size and the number of new ones. The new ones stand at the place, the old ones round them (with "at the end" none behind them); the old elements and their block are gone.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Text@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@Drop@4")
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@V?$allocator@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@std@@@std@@IAEXPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@ABU34@ABU__false_type@2@I_N@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Block { char* at; size_t size; bool live; };                   // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_count, g_wrong; static double g_room[32768], g_first[65536]; static size_t g_used, g_firstUsed; static bool g_on;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_firstUsed; g_firstUsed += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    if (!p || !g_on) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int n = 0; for (int i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static void NewHeap() { if (!g_on) setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
template<class T> class CArray { public: T* start; T* finish; T* room; };
static void Make(CArray<long>* a, int id) { int n = id % 4, j; a->start = n ? (long*)malloc(4 * n + 8) : 0; a->finish = a->start + n; a->room = n ? a->start + n + 2 : 0; for (j = 0; j < n; ++j) a->start[j] = id * 16 + j; }
static bool Own(const CArray<long>& a, int id, int spare)                  // the words of the number, in a block of its own that is as large as it has to be
{
    int n = id % 4, j, k = 0; if (!n) return !a.start && !a.finish && !a.room; if (a.finish - a.start != n || a.room - a.finish != spare) return false;
    for (j = 0; j < n; ++j) if (a.start[j] != id * 16 + j) return false; while (k < g_count && !(g_blocks[k].live && g_blocks[k].at == (char*)a.start)) ++k; return k < g_count && g_blocks[k].size == 4u * (n + spare);
}
static int Blocks(int first, int n) { int c = 0; for (int i = 0; i < n; ++i) c += (first + i) % 4 != 0; return c; }
static int g_names[64], g_texts;                                            // a text is the address of its counter
class CStaticMapGenerationVisibiilityInfo { public: struct CSeaBodyDesc { int* Identifier; CArray<long> Maps; }; }; typedef CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc Desc;
static void Make(Desc* d, int id) { d->Identifier = g_names + id; ++g_names[id]; Make(&d->Maps, id); }
static bool Own(const Desc& d, int id, int spare) { return d.Identifier == g_names + id && Own(d.Maps, id, spare); }
extern "C" void* __fastcall Text(int** self, int, int* const* other) { *self = *other; ++**other; ++g_texts; return self; }
extern "C" void __fastcall Drop(int** self) { --**self; *self = 0; }
struct List { Desc *start, *finish, *room; };
extern "C" void __fastcall Row(List* self, int, Desc* place, const Desc* value, const void* type, unsigned int count, bool atEnd);
int main()
{
    for (int n = 0; n < 6; ++n) for (int place = 0; place <= n; ++place) for (int count = n ? 0 : 1; count < 9; ++count) for (int which = 0; which < 3; ++which) {
        int i, k = 0, ids[16], length = n + (n > count ? n : count); bool inside = which == 1 && n > 0, atEnd = which == 2; char type; NewHeap(); memset(g_names, 0, sizeof g_names); List list; Desc other;
        list.start = n ? (Desc*)malloc(n * sizeof(Desc)) : 0; list.finish = list.room = list.start + n; for (i = 0; i < n; ++i) Make(list.start + i, 1 + i); int value = inside ? 1 : 9; if (!inside) Make(&other, 9);
        for (i = 0; i < place; ++i) ids[k++] = 1 + i; for (i = 0; i < count; ++i) ids[k++] = value; if (!atEnd) for (i = place; i < n; ++i) ids[k++] = 1 + i;
        int blocks = 0, texts[16] = { 0 }; for (i = 0; i < k; ++i) { blocks += ids[i] % 4 != 0; ++texts[ids[i]]; } if (!inside) ++texts[9];
        Row(&list, 0, list.start + place, inside ? list.start : &other, &type, count, atEnd);
        WANT(list.finish - list.start == k && list.room - list.start == length && g_wrong == 0); for (i = 0; i < k; ++i) WANT(Own(list.start[i], ids[i], 0)); WANT(Live() == 1 + blocks + !inside);
        for (i = 0; i < g_count; ++i) if (g_blocks[i].at == (char*)list.start) WANT(g_blocks[i].size == length * sizeof(Desc)); for (i = 1; i < 12; ++i) WANT(g_names[i] == texts[i]); if (g_bad) return 1;
    }
    printf(g_bad ? "0051c110_TEST FAIL\n" : "0051c110_TEST PASS\n");
    return g_bad ? 1 : 0;
}
