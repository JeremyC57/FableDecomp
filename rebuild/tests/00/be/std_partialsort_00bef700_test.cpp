// Links the row's object: std::__partial_sort over pair<pair<long, long>, CEngineTextureDecal>. The first part is made a heap; every element of the rest whose key pair is
// less than that of the first element is handed to __pop_heap with a copy of itself, blends and all (the callee owns it); then the heap is sorted. The three
// callees are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
struct Desc { unsigned long w[4]; };
struct Vec { char *first, *last, *end; };
struct Elem { long Key, Key2; long Texture, Id; Vec Blends; };
static int g_descs = 0;
extern "C" Desc* __fastcall DescCopy(Desc* self, int, const Desc* other) { ++g_descs; *self = *other; return self; }   // 0x005BAA49
static void Make(Elem& e, unsigned long seed, int blends)
{
    int i; e.Key = seed + 7; e.Key2 = seed + 8; e.Texture = seed; e.Id = seed + 1; e.Blends.first = e.Blends.last = e.Blends.end = 0;
    if (blends) { e.Blends.first = (char*)malloc(blends * 16); e.Blends.last = e.Blends.end = e.Blends.first + blends * 16; }
    for (i = 0; i < blends * 4; ++i) ((unsigned long*)e.Blends.first)[i] = seed * 100 + i;
}
static bool Is(const Elem& e, unsigned long seed, int blends)        // the values of Make in a block of their own size
{
    int i; if (e.Key != (long)seed + 7 || e.Key2 != (long)seed + 8 || e.Texture != (long)seed || e.Id != (long)seed + 1) return false;
    if (e.Blends.last != e.Blends.first + blends * 16 || e.Blends.end != e.Blends.last) return false;
    if (blends ? !IsBlock(e.Blends.first, blends * 16) : e.Blends.first != 0) return false;
    for (i = 0; i < blends * 4; ++i) if (((unsigned long*)e.Blends.first)[i] != seed * 100 + i) return false;
    return true;
}
struct Less { char none; };
extern "C" void __fastcall Row(Elem* first, Elem* middle, Elem* last, Elem* type, Less compare);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@20=??$__partial_sort@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@000V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
static Elem *g_items, *g_middle; static int g_made = 0, g_sorted = 0, g_pops = 0, g_popped[16];
static void MakeHeap(Elem* first, Elem* last, void* type, int* distance)
{ CHECK(first == g_items && last == g_middle && type == 0 && distance == 0 && g_sorted == 0 && g_pops == 0); ++g_made; }
static void SortHeap(Elem* first, Elem* last) { CHECK(first == g_items && last == g_middle && g_made == 1); ++g_sorted; }
static void PopHeap(Elem* first, Elem* last, Elem* result, Elem& value, int* distance)
{
    int at = result - g_items;
    CHECK(first == g_items && last == g_middle && distance == 0 && g_made == 1 && g_sorted == 0);
    CHECK(value.Key == result->Key && value.Key2 == result->Key2 && value.Texture == at && value.Id == at + 50 && value.Blends.first != result->Blends.first);
    CHECK(IsBlock(value.Blends.first, 16) && value.Blends.last == value.Blends.first + 16 && *(int*)value.Blends.first == at * 3);
    free(value.Blends.first); g_popped[g_pops++] = at;
}
// the types of the callee's name
class CEngineTextureDecal { long w[5]; };
template <class K, class V> class CKeyPairCompareLess { char none; };
namespace std { template <class A, class B> struct pair { A first; B second; };
template <class I, class C, class T, class D> void __fastcall __make_heap(I first, I last, C compare, T* type, D* distance);
template <class I, class C> void __fastcall sort_heap(I first, I last, C compare);
template <class I, class T, class C, class D> void __fastcall __pop_heap(I first, I last, I result, T value, C compare, D* distance); }
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> TEntry; typedef CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal> TLess;
template <> void __fastcall std::__make_heap(TEntry* first, TEntry* last, TLess, TEntry* type, int* distance) { MakeHeap((Elem*)first, (Elem*)last, type, distance); }      // 0x00BEEE40
template <> void __fastcall std::sort_heap(TEntry* first, TEntry* last, TLess) { SortHeap((Elem*)first, (Elem*)last); }      // 0x00BEF350
template <> void __fastcall std::__pop_heap(TEntry* first, TEntry* last, TEntry* result, TEntry value, TLess, int* distance)
{ PopHeap((Elem*)first, (Elem*)last, (Elem*)result, (Elem&)value, distance); }      // 0x00BEEDA0
int main()
{
    static const long keys[8][2] = { { 5, 5 }, { 3, 9 }, { 5, 4 }, { 5, 5 }, { 5, 6 }, { 4, 9 }, { 6, 1 }, { -7, 0 } };
    Elem e[8]; Less less = { 0 }; int i, live; g_items = e; g_middle = e + 2;
    for (i = 0; i < 8; ++i) {
        e[i].Key = keys[i][0]; e[i].Key2 = keys[i][1]; e[i].Texture = i; e[i].Id = i + 50; e[i].Blends.first = (char*)malloc(16); e[i].Blends.last = e[i].Blends.end = e[i].Blends.first + 16; *(int*)e[i].Blends.first = i * 3;
    }
    live = Live();
    Row(e, e + 2, e + 8, 0, less);
    CHECK(g_made == 1 && g_sorted == 1 && g_pops == 3); CHECK(g_popped[0] == 2 && g_popped[1] == 5 && g_popped[2] == 7);
    CHECK(Live() == live && g_wrong == 0);
    g_made = g_sorted = g_pops = 0; g_middle = e;
    Row(e, e, e, 0, less); CHECK(g_made == 1 && g_sorted == 1 && g_pops == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bef700_TEST PASS\n");
    return 0;
}
