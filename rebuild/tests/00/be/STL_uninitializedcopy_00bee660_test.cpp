// Links the row's object: std::__uninitialized_copy over pair<pair<long, long>, CEngineTextureDecal>. Every element is copied into raw memory in order, its blends into a block of their own size
// through the copy constructor of CCompositeBlendDesc (bound here); the source stays as it is and the end of the copies is returned.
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
extern "C" Elem* __fastcall Row(Elem* first, Elem* last, Elem* result, const void* tag);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@16=??$__uninitialized_copy@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@00ABU__false_type@0@@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
int main()
{
    Elem source[4], out[5]; int i, live; char tag = 0; const int blends[4] = { 2, 0, 1, 3 };
    CHECK(sizeof(Elem) == 28);
    std::memset(out, 0xCD, sizeof(out));
    for (i = 0; i < 4; ++i) Make(source[i], 10 * (i + 1), blends[i]);
    live = Live();
    CHECK(Row(source, source, out, &tag) == out && Live() == live && out[0].Texture == (long)0xCDCDCDCD);
    CHECK(Row(source, source + 4, out, &tag) == out + 4);
    CHECK(g_descs == 6 && Live() == live + 3 && g_wrong == 0);
    for (i = 0; i < 4; ++i) CHECK(Is(out[i], 10 * (i + 1), blends[i]) && Is(source[i], 10 * (i + 1), blends[i]));
    for (i = 0; i < 4; ++i) CHECK(blends[i] == 0 || out[i].Blends.first != source[i].Blends.first);
    for (i = 0; i < 4; i += 2) CHECK(out[4].Texture == (long)0xCDCDCDCD && out[4].Blends.first == (char*)0xCDCDCDCD);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bee660_TEST PASS\n");
    return 0;
}
