// Leaf: ?DestroyMembers@CObject_00a377a0@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A377A0, 19 bytes, thiscall. No reference to it is known in retail; the name is descriptive.
// Body: destroy the string at +0x10 (CCharString::~CCharString 0x0099EAE0), then tail-call ~_List_base<CClass*> 0x00A376A0 on the list at +0x0.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
class CClass;
class CCharString { public:
    void* PStringData;
    ~CCharString();                         // 0x0099EAE0
};
#pragma pack(push, 1)
struct CObject_00a377a0 {
    std::_List_base<CClass*, std::allocator<CClass*> > First;   // +0x0
    unsigned char _pad[0xc];
    CCharString Second;                         // +0x10
    void DestroyMembers();
};
#pragma pack(pop)
void CObject_00a377a0::DestroyMembers()
{
    Second.~CCharString();
    First.~_List_base();
}
