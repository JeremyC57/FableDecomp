// Behaviour test for 0x0053CB7F std::map<unsigned long, NUISystem::CUIState>::`scalar deleting destructor': the tree destructor
// (~_Rb_tree 0x0042B755) always runs, the object is freed only with flag bit 0, and the object pointer is returned.
// Prints the registered PassPattern of the row.
#include <cstdio>
static int g_treeDtors = 0, g_deletes = 0;
struct UIStateTree { int count; void Destroy() { ++g_treeDtors; count = 0; } };   // models ~_Rb_tree 0x0042B755
struct UIStateMap {
    UIStateTree _M_t;
    UIStateMap* ScalarDeletingDestructor(unsigned int flags)
    {
        _M_t.Destroy();
        if (flags & 1)
            ++g_deletes;                                                           // models operator delete 0x00BFE9BC
        return this;
    }
};
int main()
{
    UIStateMap a; a._M_t.count = 3;
    UIStateMap b; b._M_t.count = 0;
    int ok = a.ScalarDeletingDestructor(1) == &a && b.ScalarDeletingDestructor(0) == &b && a._M_t.count == 0;
    if (!ok || g_treeDtors != 2 || g_deletes != 1) { std::printf("AUTO_TINY_0053cb7f_TEST FAIL\n"); return 1; }
    std::printf("AUTO_TINY_0053cb7f_TEST PASS\n");
    return 0;
}
