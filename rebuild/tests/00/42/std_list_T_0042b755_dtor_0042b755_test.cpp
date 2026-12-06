// Host model of 0x0042B755 std::_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...>::~_Rb_tree (STLport 4.6):
// clear() (0x0042ABE1), then free the header node when there is one.
#include <cstdio>
#include <cstdlib>
static int g_cleared = 0; static void* g_freed = 0;
struct Tree {
    void* header; unsigned long count;
    void clear() { ++g_cleared; count = 0; }
    ~Tree() { clear(); if (header) { g_freed = header; std::free(header); } }
};
int main() {
    void* n = std::malloc(0x38);
    { Tree t; t.header = n; t.count = 2; }
    bool ok = g_cleared == 1 && g_freed == n;
    { Tree t; t.header = 0; t.count = 0; }
    ok = ok && g_cleared == 2 && g_freed == n;
    std::printf(ok ? "0042b755_TEST PASS\n" : "0042b755_TEST FAIL\n");
    return ok ? 0 : 1;
}
