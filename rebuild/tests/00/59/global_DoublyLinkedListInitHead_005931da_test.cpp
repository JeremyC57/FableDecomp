// Behaviour test for 0x005931DA: STLport list<NUISystem::CEditBox*>::list(const allocator_type&) (shared stlport/fable_containers.h). The
// new list owns one sentinel node linked to itself (empty, begin() == end()); two pushes then link in order.
// Pass: CIRCULARINIT_005931da_PASS
#include <cstdio>
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
int main()
{
    std::allocator<NUISystem::CEditBox*> a;
    std::list<NUISystem::CEditBox*> l(a);
    void** sentinel = *(void***)&l;
    if (!sentinel || sentinel[0] != sentinel || sentinel[1] != sentinel || l.size() != 0) { std::printf("005931da FAIL\n"); return 1; }
    l.push_back((NUISystem::CEditBox*)0x10);
    l.push_back((NUISystem::CEditBox*)0x20);
    if (l.size() != 2 || l.front() != (NUISystem::CEditBox*)0x10 || l.back() != (NUISystem::CEditBox*)0x20) { std::printf("005931da FAIL\n"); return 1; }
    std::printf("CIRCULARINIT_005931da_PASS\n");
    return 0;
}
