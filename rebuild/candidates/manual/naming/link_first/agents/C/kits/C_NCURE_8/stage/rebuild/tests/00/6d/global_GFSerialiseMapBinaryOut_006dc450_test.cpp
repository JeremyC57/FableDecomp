// Links the row's object: GFSerialiseMapBinaryOut<CHeroStatIncreaseData, EDamageAttribute>. The number of elements, then every key and its value in the order of the keys;
// the traits object of the values starts with an empty map and is destroyed at the end. WriteSLONG and the traits' TransferBinaryOut are bound here.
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
struct Tree;
struct Node { long Colour; Node *Up, *Left, *Right; long Key; };      // the value follows the key at +0x14
struct Tree { Node* Header; unsigned int Count; long Compare; };
static bool Empty(const Tree& t) { return t.Count == 0 && t.Header->Up == 0 && t.Header->Left == t.Header && t.Header->Right == t.Header; }
static Node* Header() { Node* h = (Node*)malloc(24); h->Colour = 0; h->Up = 0; h->Left = h->Right = h; return h; }
static void One(Tree& t)                                             // a tree <EHeroExperienceStatCategory, float> with a root and two leaves
{
    Node* n[3]; int i; for (i = 0; i < 3; ++i) { n[i] = (Node*)malloc(24); n[i]->Left = n[i]->Right = 0; n[i]->Key = i; }
    if (!t.Header) t.Header = Header(); t.Header->Up = n[1]; n[1]->Up = t.Header; n[1]->Left = n[0]; n[1]->Right = n[2]; n[0]->Up = n[2]->Up = n[1]; t.Header->Left = n[0]; t.Header->Right = n[2]; t.Count = 3;
}
extern "C" void __fastcall Row(void* stream, const Tree* map);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=??$GFSerialiseMapBinaryOut@VCHeroStatIncreaseData@@W4EDamageAttribute@@U?$less@W4EDamageAttribute@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EDamageAttribute@@VCHeroStatIncreaseData@@U?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@VCHeroStatIncreaseData@@@std@@@4@@std@@@Z")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=@WriteLong@12")
#pragma comment(linker, "/alternatename:?TransferBinaryOut@?$CPersistTraits@VCHeroStatIncreaseData@@@@QAEXAAVCDataOutputStream@@ABVCHeroStatIncreaseData@@@Z=@ValueOut@16")
static long g_log[64]; static int g_logs = 0; static const void* g_stream; static const Tree* g_traits = 0;
extern "C" void __fastcall WriteLong(void* self, int, long value) { CHECK(self == g_stream); g_log[g_logs++] = value; }
extern "C" void __fastcall ValueOut(Tree* self, int, void* stream, const long* data)
{
    CHECK(stream == g_stream); g_log[g_logs++] = 1000 + data[-1]; CHECK(g_logs >= 2 && g_log[g_logs - 2] == data[-1]);
    if (!g_traits) { g_traits = self; CHECK(IsBlock(self->Header, 24) && Empty(*self) && *(char*)&self->Header->Colour == 0); One(*self); }        // the default value gets three elements: the row frees them
    CHECK(self == g_traits);
}
static Node g_header, g_nodes[8];
static void Insert(Tree& t, int i, long key)                         // a plain search tree, not balanced: more shapes for the walk
{
    Node *n = g_nodes + i, *up = t.Header, *at = t.Header->Up; bool left = true; n->Key = key; n->Left = n->Right = 0;
    while (at) { up = at; left = key < at->Key; at = left ? at->Left : at->Right; }
    n->Up = up; if (up == t.Header) { t.Header->Up = t.Header->Left = t.Header->Right = n; } else if (left) { up->Left = n; if (up == t.Header->Left) t.Header->Left = n; } else { up->Right = n; if (up == t.Header->Right) t.Header->Right = n; }
    ++t.Count;
}
int main()
{
    static const long orders[6][6] = { { 1, 2, 3, 4, 5, 6 }, { 6, 5, 4, 3, 2, 1 }, { 4, 2, 6, 1, 3, 5 }, { 1, 6, 2, 5, 3, 4 }, { 3, 1, 2, 6, 4, 5 }, { 5, 1, 4, 2, 3, 6 } };
    int c, n, i, before = Live(); char stream; g_stream = &stream;
    for (c = 0; c < 6; ++c) for (n = 0; n <= 6; ++n) {
        Tree t = { &g_header, 0, 0 }; long last = 0; g_header.Colour = 0; g_header.Up = 0; g_header.Left = g_header.Right = &g_header;
        for (i = 0; i < n; ++i) Insert(t, i, orders[c][i]);
        g_logs = 0; g_traits = 0; Row(&stream, &t);
        CHECK(g_logs == 1 + 2 * n && g_log[0] == n); for (i = 0; i < n; ++i) { CHECK(g_log[1 + 2 * i] > last && g_log[2 + 2 * i] == 1000 + g_log[1 + 2 * i]); last = g_log[1 + 2 * i]; }
        CHECK(Live() == before && g_wrong == 0 && t.Count == n);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PASS generic stat-map serialization exact source\n");
    return 0;
}
