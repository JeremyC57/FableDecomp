// Behaviour test for 0x0081E9C0, CMap::PeekScriptedMapBrush(long) const. It links the row's object.
// The walk gives back the brush with this number, counted from 0; a number past the end, a negative one or an empty list ends in `throw;`, which here gives the exception 77 of the caller again.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Walk@12=?PeekScriptedMapBrush@CMap@@QBEABVCScriptedMapBrush@@J@Z")

extern "C" void* __fastcall Walk(const void* map, int, long brush_no);

struct Node { Node* Next; Node* Prev; unsigned char Brush[0x54]; };
static Node g_head, g_nodes[4]; static unsigned long g_map[8]; static bool g_bad;

static void Run(int count, long brush_no, int expected)   // expected: the number of the brush, -1 for a throw
{
    Node* last = &g_head; for (int i = 0; i < count; ++i) { last->Next = &g_nodes[i]; g_nodes[i].Prev = last; last = &g_nodes[i]; } last->Next = &g_head; g_head.Prev = last;
    g_map[3] = (unsigned long)&g_head; int got = -1;
    try { throw 77; } catch (int) {
        try { void* brush = Walk(g_map, 0, brush_no); got = -2; for (int k = 0; k < 4; ++k) if (brush == g_nodes[k].Brush) got = k; } catch (int thrown) { if (thrown != 77) g_bad = true; }
    }
    if (got != expected) { std::printf("brush %ld of %d: %d, expected %d\n", brush_no, count, got, expected); g_bad = true; }
}

int main()
{
    Run(4, 0, 0); Run(4, 1, 1); Run(4, 3, 3); Run(4, 4, -1); Run(4, -1, -1); Run(1, 0, 0); Run(1, 1, -1); Run(0, 0, -1);
    if (g_bad) { std::printf("0081e9c0_TEST FAIL\n"); return 1; }
    std::printf("0081e9c0_TEST PASS\n"); return 0;
}
