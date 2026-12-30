// std::list_T_0072d510::~list_T_0072d510() -- STLport list destructor: clear the nodes (_List_base<CTCSpecialAbilities::CUndeadFollower>::clear @ 0x0072D4D0) then free the sentinel node
// Leaf: ??1list_T_0072d510@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072D510, 25 bytes.
// The class of the destructor is not identified; its name is descriptive.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_CUNDEADFOLLOWER_ONE
#include "fable_string.h"
#include "engine/CTCSpecialAbilities.h"
extern "C" void __cdecl free(void*);

namespace std {
struct list_T_0072d510 {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_0072d510();
};
}

std::list_T_0072d510::~list_T_0072d510()
{
    reinterpret_cast<std::_List_base<CTCSpecialAbilities::CUndeadFollower, std::allocator<CTCSpecialAbilities::CUndeadFollower> >*>(this)->clear();   // 0x0072D4D0
    if (_M_node)
        free(_M_node);
}
