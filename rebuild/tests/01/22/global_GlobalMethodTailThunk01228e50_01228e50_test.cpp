// Behaviour test for 0x01228E50 NUISystem::CHoverable::`dynamic atexit destructor for 'GAlreadyHovered'': the row's defines, include
// and definition verbatim. ~_List_base is declared only there (the landed 0x0055C300); this test supplies it with the constructor and checks that
// the compiler-registered atexit destructor runs it once, on the static, after main returns.
#include <stdio.h>
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CScrollBar.h"
std::list<NUISystem::CHoverable*> NUISystem::CHoverable::GAlreadyHovered;   // 0x013B8AD4

static int g_ok = 0;
static int g_dtors = 0;
static void* g_list = 0;
template <> std::_List_base<NUISystem::CHoverable*, std::allocator<NUISystem::CHoverable*> >::_List_base(const std::allocator<NUISystem::CHoverable*>&)
    : _M_node(std::allocator<std::_List_node<NUISystem::CHoverable*> >(), 0) { g_list = this; }
template <> std::_List_base<NUISystem::CHoverable*, std::allocator<NUISystem::CHoverable*> >::~_List_base()
{
    ++g_dtors;
    if (g_ok && this == g_list && g_dtors == 1) printf("AUTO_TINY_01228e50_TEST PASS\n");
    else printf("AUTO_TINY_01228e50_TEST FAIL\n");
}

int main()
{
    if (g_list == 0 || g_dtors != 0) { printf("AUTO_TINY_01228e50_TEST FAIL\n"); return 1; }
    g_ok = 1;
    return 0;   // the atexit destructor prints PASS
}
