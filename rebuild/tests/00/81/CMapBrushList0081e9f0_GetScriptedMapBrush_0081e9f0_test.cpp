// Behaviour test for 0x0081E9F0, CMap::PeekScriptedMapBrush(const CCharString&) const. It links the row's object.
// The walk gives back the first brush whose name is equal: the same string block, or the same length and Compare 0. A null block is equal to nothing but itself. No brush fits: `throw;`, which here gives the exception 77 of the caller again.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Walk@12=?PeekScriptedMapBrush@CMap@@QBEABVCScriptedMapBrush@@ABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ=@GetName@4")
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=@Compare@8")

extern "C" void* __fastcall Walk(void* map, int, const void* name);

struct Text { const char* Data; unsigned long Length; };
struct Node { Node* Next; Node* Prev; unsigned char Brush[0x54]; Text*& Name() { return *(Text**)(Brush + 0x48); } };
static Node g_head, g_nodes[4]; static unsigned long g_map[8]; static bool g_bad; static int g_compares;
extern "C" const void* __fastcall GetName(const unsigned char* brush) { return brush + 0x48; }
extern "C" long __fastcall Compare(const char* a, const char* b) { ++g_compares; return std::strcmp(a, b); }

static void Run(const char* what, int count, Text* name, int expected, int compares)   // expected: the number of the brush, -1 for a throw
{
    Node* last = &g_head; for (int i = 0; i < count; ++i) { last->Next = &g_nodes[i]; g_nodes[i].Prev = last; last = &g_nodes[i]; } last->Next = &g_head; g_head.Prev = last;
    g_map[3] = (unsigned long)&g_head; g_compares = 0; int got = -1;
    try { throw 77; } catch (int) {
        try { void* brush = Walk(g_map, 0, &name); got = -2; for (int k = 0; k < 4; ++k) if (brush == g_nodes[k].Brush) got = k; } catch (int thrown) { if (thrown != 77) g_bad = true; }
    }
    if (got != expected || g_compares != compares) { std::printf("%s: brush %d after %d compares, expected %d after %d\n", what, got, g_compares, expected, compares); g_bad = true; }
}

int main()
{
    static Text a = { "MARKET", 6 }, b = { "TEMPLE", 6 }, c = { "ARENA", 5 }, a2 = { "MARKET", 6 }, b2 = { "TEMPLE", 6 }, other = { "HARBOR", 6 }, longer = { "TEMPLES", 7 };
    g_head.Name() = &other; g_nodes[0].Name() = &a; g_nodes[1].Name() = &c; g_nodes[2].Name() = &b; g_nodes[3].Name() = &b2;
    Run("same block", 4, &a, 0, 0); Run("equal text", 4, &a2, 0, 1); Run("two of one name, the first", 4, &b2, 2, 2); Run("another length", 4, &longer, -1, 0);
    Run("the head is no brush", 4, &other, -1, 3); Run("empty list", 0, &a, -1, 0); Run("null name", 4, 0, -1, 0);
    g_nodes[0].Name() = 0; Run("null in the list", 4, &b, 2, 0); Run("null for null", 4, 0, 0, 0);
    if (g_bad) { std::printf("0081e9f0_TEST FAIL\n"); return 1; }
    std::printf("0081e9f0_TEST PASS\n"); return 0;
}
