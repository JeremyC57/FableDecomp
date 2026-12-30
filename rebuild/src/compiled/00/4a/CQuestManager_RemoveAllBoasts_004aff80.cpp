// CQuestManager::RemoveAllBoasts  @ 004aff80
// Leaf: ?RemoveAllBoasts@CQuestManager@@QAEXXZ

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE   // std::_List_base::clear is called, not expanded
#include "stlport/fable_containers.h"

class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};  // 0x49d870

class CQuestManager { public:
    class CBoast;
    char pad[0x64];
    int  field64;    // +0x64
    std::_List_base<CBoast, std::allocator<CBoast> > a;     // +0x68
    std::_List_base<CBoast, std::allocator<CBoast> > b;     // +0x6c
    void RemoveAllBoasts();
};

void CQuestManager::RemoveAllBoasts()
{
    this->a.clear();
    this->b.clear();
    this->field64 = CWorld::GetFrame();
}