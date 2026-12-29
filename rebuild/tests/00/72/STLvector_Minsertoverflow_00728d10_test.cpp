// Links the row's object: std::vector<CMeshMorphSetParts>::_M_insert_overflow. A new block for size + max(size, n) parts takes the parts before the position,
// n copies of the value and, unless atEnd, the parts behind it (copy constructor of the morph vector 0x005BBDF1, bound here); the old parts with their morphs
// and blends and the old block are freed.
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
struct Elem { long Texture, Id; Vec Blends; };
static void Make(Elem& e, unsigned long seed, int blends)
{
    int i; e.Texture = seed; e.Id = seed + 1; e.Blends.first = e.Blends.last = e.Blends.end = 0;
    if (blends) { e.Blends.first = (char*)malloc(blends * 16); e.Blends.last = e.Blends.end = e.Blends.first + blends * 16; }
    for (i = 0; i < blends * 4; ++i) ((unsigned long*)e.Blends.first)[i] = seed * 100 + i;
}
static bool Is(const Elem& e, unsigned long seed, int blends)        // the values of Make in a block of their own size
{
    int i; if (e.Texture != (long)seed || e.Id != (long)seed + 1) return false;
    if (e.Blends.last != e.Blends.first + blends * 16 || e.Blends.end != e.Blends.last) return false;
    if (blends ? !IsBlock(e.Blends.first, blends * 16) : e.Blends.first != 0) return false;
    for (i = 0; i < blends * 4; ++i) if (((unsigned long*)e.Blends.first)[i] != seed * 100 + i) return false;
    return true;
}
struct Part { unsigned long Index; Vec Morphs; };
extern "C" void __fastcall Row(Vec* self, int, Part* position, const Part* value, const void* tag, unsigned int n, bool atEnd);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@VCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@V?$allocator@VCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@@std@@@std@@IAEXPAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@ABV345@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:??0?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@QAE@ABV01@@Z=@VecCopy@12")
struct Set { Vec Parts, Originals; };
static void Fill(Vec& v, int elements, int room, const int* blends)  // morphs with blends in a block for `room` morphs
{
    int i; Elem* e = room ? (Elem*)malloc(room * sizeof(Elem)) : 0; for (i = 0; i < elements; ++i) Make(e[i], 10 * i, blends[i]);
    v.first = (char*)e; v.last = (char*)(e + elements); v.end = (char*)(e + room);
}
static int g_copies = 0;
extern "C" Vec* __fastcall VecCopy(Vec* self, int, const Vec* other)  // 0x005BBDF1; here only the number of morphs is copied, in a block of its own
{ int n = (other->last - other->first) / sizeof(Elem); ++g_copies; self->first = (char*)malloc(8); *(int*)self->first = n + 100; self->last = self->end = 0; return self; }
static bool Copied(const Part& p, unsigned long index, int morphs) { return p.Index == index && IsBlock(p.Morphs.first, 8) && *(int*)p.Morphs.first == morphs + 100; }
int main()
{
    static const int blends[4] = { 2, 0, 1, 3 };
    static const struct { int size, spare, at, n; bool atEnd; } cases[] = { { 3, 0, 1, 1, false }, { 3, 1, 2, 5, false }, { 4, 0, 4, 1, true }, { 4, 0, 0, 1, false }, { 0, 0, 0, 1, true }, { 3, 6, 1, 2, true } };
    int c, i; char tag = 0; Part value; value.Index = 900; Fill(value.Morphs, 4, 4, blends);
    for (c = 0; c < 6; ++c) {
        int size = cases[c].size, at = cases[c].at, n = cases[c].n, room = size + (size > n ? size : n), behind = cases[c].atEnd ? 0 : size - at, before = Live();
        Vec v = { 0, 0, 0 }; Part* e = 0;
        if (size) { e = (Part*)malloc((size + cases[c].spare) * sizeof(Part)); v.first = (char*)e; v.last = (char*)(e + size); v.end = (char*)(e + size + cases[c].spare); }
        for (i = 0; i < size; ++i) { e[i].Index = 10 * i; Fill(e[i].Morphs, i, i ? i + 1 : 0, blends); }
        g_copies = 0;
        Row(&v, 0, e + at, &value, &tag, n, cases[c].atEnd);
        e = (Part*)v.first;
        CHECK(IsBlock(e, room * sizeof(Part))); CHECK(v.last == (char*)(e + at + n + behind) && v.end == (char*)(e + room));
        for (i = 0; i < at; ++i) CHECK(Copied(e[i], 10 * i, i));
        for (i = 0; i < n; ++i) CHECK(Copied(e[at + i], 900, 4));
        for (i = 0; i < behind; ++i) CHECK(Copied(e[at + n + i], 10 * (at + i), at + i));
        CHECK(g_copies == at + n + behind); CHECK(Live() == before + 1 + g_copies); CHECK(g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00728d10_TEST PASS\n");
    return 0;
}
