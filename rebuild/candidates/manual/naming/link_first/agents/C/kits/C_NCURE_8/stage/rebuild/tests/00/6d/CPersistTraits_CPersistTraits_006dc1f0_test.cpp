// Links the row's object: CPersistTraits<CHeroStatIncreaseData>::~CPersistTraits. The nodes of the default value's map and its header are freed.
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
extern "C" void __fastcall Row(Tree* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=??1?$CPersistTraits@VCHeroStatIncreaseData@@@@QAE@XZ")
int main()
{
    int before = Live(); Tree t = { 0, 0, 0 }; Tree empty = { 0, 0, 0 };
    One(t); CHECK(Live() == before + 4);
    { Node* header = t.Header; int count = g_count; Row(&t, 0); CHECK(Live() == before && g_wrong == 0 && g_count == count); CHECK(t.Header == header && t.Count == 0); }
    empty.Header = Header(); Row(&empty, 0); CHECK(Live() == before && g_wrong == 0);
    empty.Header = 0; Row(&empty, 0); CHECK(Live() == before && g_wrong == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006dc1f0_TEST PASS\n");
    return 0;
}
