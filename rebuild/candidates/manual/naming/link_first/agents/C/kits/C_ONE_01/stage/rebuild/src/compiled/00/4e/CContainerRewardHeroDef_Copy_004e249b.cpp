// Leaf: ?Copy@CContainerRewardHeroDef@@UAEXPBVCDefClassBase@@@Z
// CContainerRewardHeroDef::Copy  0x004e249b
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"                       // retail def chain (0x25 packed, vtable 0x01230BCC)

// member object at +0x28 with a Copy(const T&) method -> 0x4e24ba
class CDefIndex;
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "stlport/fable_containers.h"
class CContainerRewardHeroDef : public CDefClassBase { public:
    virtual void Copy(const CDefClassBase* src);
    std::vector<CDefIndex> Items;                 // +0x28 (descriptive)
};
void CContainerRewardHeroDef::Copy(const CDefClassBase* src)
{
    *this = *(const CContainerRewardHeroDef*)src;
}
