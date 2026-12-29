// Links the row's object: std::__insertion_sort over pair<pair<long, long>, CEngineTextureDecal>. Every element from the second on, in order, is handed to __linear_insert
// (bound here) with the first element and a copy of itself, blends and all; the callee owns the copy. An empty range does nothing.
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
extern "C" void __fastcall Row(Elem* first, Elem* last, Less compare);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=??$__insertion_sort@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
static Elem *g_items; static int g_calls = 0;
static const int g_blends[4] = { 2, 0, 1, 3 };
static void Insert(Elem* first, Elem* last, Elem& value)
{
    int at = g_calls + 1;
    CHECK(first == g_items && last == g_items + at && Is(value, 10 * (at + 1), g_blends[at]) && (g_blends[at] == 0 || value.Blends.first != last->Blends.first));
    if (value.Blends.first) free(value.Blends.first);
    ++g_calls;
}
// the types of the callee's name
class CEngineTextureDecal { long w[5]; };
template <class K, class V> class CKeyPairCompareLess { char none; };
namespace std { template <class A, class B> struct pair { A first; B second; };
template <class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C compare); }
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> TEntry; typedef CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal> TLess;
template <> void __fastcall std::__linear_insert(TEntry* first, TEntry* last, TEntry value, TLess) { Insert((Elem*)first, (Elem*)last, (Elem&)value); }      // 0x00BEF2B0
int main()
{
    Elem e[4]; Less less = { 0 }; int i, live; g_items = e;
    for (i = 0; i < 4; ++i) Make(e[i], 10 * (i + 1), g_blends[i]);
    live = Live();
    Row(e, e, less); CHECK(g_calls == 0);
    Row(e, e + 1, less); CHECK(g_calls == 0);
    Row(e, e + 4, less); CHECK(g_calls == 3 && g_descs == 4 && Live() == live && g_wrong == 0);
    for (i = 0; i < 4; ++i) CHECK(Is(e[i], 10 * (i + 1), g_blends[i]));
    g_calls = 0; Row(e, e + 2, less); CHECK(g_calls == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bef640_TEST PASS\n");
    return 0;
}
