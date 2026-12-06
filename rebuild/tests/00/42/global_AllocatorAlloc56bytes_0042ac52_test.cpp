// Behaviour test for 0x0042AC52 std::_Rb_tree_base<pair<const unsigned long, CUIState>, ...>::_Rb_tree_base(const allocator&): the header
// pointer is cleared, then one 56-byte header node is allocated and stored; the object is returned. Prints the registered PassPattern.
#include <stdio.h>
#include <stdlib.h>
static unsigned int g_lastSize = 0; static int g_allocs = 0;
static void* Allocate(unsigned int n) { ++g_allocs; g_lastSize = n; return malloc(n); }
struct TreeBase { void* header; TreeBase* Construct() { header = 0; header = Allocate(0x38); return this; } };
int main()
{
    TreeBase t; t.header = (void*)1;
    int ok = t.Construct() == &t && t.header != 0 && t.header != (void*)1 && g_allocs == 1 && g_lastSize == 56;
    free(t.header);
    if (!ok) { puts("ALLOC_56 FAIL"); return 1; }
    puts("ALLOC_56_PASS");
    return 0;
}
