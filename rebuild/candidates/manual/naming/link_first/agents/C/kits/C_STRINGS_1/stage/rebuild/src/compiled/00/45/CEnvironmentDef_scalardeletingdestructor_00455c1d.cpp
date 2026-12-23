// Leaf: ?scalar_deleting_destructor@CEnvironmentDef@@QAEPAXI@Z
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#pragma optimize("s",on)
class CEnvironmentDef { public:
    char pad[0x3c];
    CCharString sub;
    ~CEnvironmentDef();
    void * scalar_deleting_destructor(unsigned int flags);
};

void * CEnvironmentDef::scalar_deleting_destructor(unsigned int flags)
{
    this->sub.CCharString::~CCharString();   // named with its class: the plain call would make the compiler emit a deleting destructor here
    this->~CEnvironmentDef();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
