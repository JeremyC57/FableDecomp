// Behaviour test for 0x005931F5: the STLport list<NUISystem::CEditBox*> base destructor. A list holding two edit-box pointers is destroyed
// through ~_List_base: clear() releases both nodes in list order, then the sentinel node is freed, last; an empty list's destructor frees
// only its sentinel. The shared stlport/fable_containers.h bodies, as the row (clear inline here).
// Pass: 005931f5_TEST PASS
#include <cstdio>
#include <stdlib.h>
#include <new>
static void* g_freed[16];
static int g_nfreed = 0;
extern "C" void test_free(void* p) { if (p && g_nfreed < 16) g_freed[g_nfreed++] = p; free(p); }
#define free test_free
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
typedef std::list<NUISystem::CEditBox*> EditBoxList;
typedef std::_List_base<NUISystem::CEditBox*, std::allocator<NUISystem::CEditBox*> > EditBoxListBase;
int main()
{
    static double buf[(sizeof(EditBoxList) + sizeof(double) - 1) / sizeof(double)];
    EditBoxList* l = new (buf) EditBoxList;
    l->push_back((NUISystem::CEditBox*)0x10);
    l->push_back((NUISystem::CEditBox*)0x20);
    void* sentinel = *(void**)l;
    void* first = *(void**)sentinel;            // _M_next of the sentinel
    void* second = *(void**)first;
    if (l->size() != 2) { std::printf("005931f5_TEST FAIL\n"); return 1; }
    g_nfreed = 0;
    static_cast<EditBoxListBase*>(l)->~EditBoxListBase();
    if (g_nfreed != 3 || g_freed[0] != first || g_freed[1] != second || g_freed[2] != sentinel) { std::printf("005931f5_TEST FAIL\n"); return 1; }
    EditBoxList* e = new (buf) EditBoxList;
    sentinel = *(void**)e;
    g_nfreed = 0;
    static_cast<EditBoxListBase*>(e)->~EditBoxListBase();
    if (g_nfreed != 1 || g_freed[0] != sentinel) { std::printf("005931f5_TEST FAIL\n"); return 1; }
    std::printf("005931f5_TEST PASS\n");
    return 0;
}
