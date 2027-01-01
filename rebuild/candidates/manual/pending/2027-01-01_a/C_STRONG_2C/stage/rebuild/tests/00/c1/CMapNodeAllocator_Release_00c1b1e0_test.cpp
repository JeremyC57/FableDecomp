// Behaviour test of 0x00C1B1E0, run on the object of the unit: gives the node to slot 0 of the allocator, then clears the pointer.
#define ROW "00c1b1e0"
#define PASS "00c1b1e0_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
struct Free_ : IMapNodeAllocator<Node> { void* node; Node** at; Node* seen; int calls; Free_() : calls(0) { } virtual void Free(void* p) { node = p; seen = *at; ++calls; } virtual void* Allocate() { CHECK(!"Allocate"); return 0; } };
static void Test()
{
    Free_ f; Node* n = &g_node[3]; f.at = &n; Dirty(&f)->IMapNodeAllocator<Node>::Release(&n); CHECK(n == 0 && f.node == &g_node[3] && f.calls == 1 && f.seen == &g_node[3]);
}
