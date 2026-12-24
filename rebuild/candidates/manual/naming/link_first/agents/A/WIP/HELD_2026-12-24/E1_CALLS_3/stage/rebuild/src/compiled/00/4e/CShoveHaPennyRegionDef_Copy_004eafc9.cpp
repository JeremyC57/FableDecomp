// Leaf: ?Copy@CShoveHaPennyRegionDef@@UAEXPBVCDefClassBase@@@Z
#define FABLE_RETAIL_CDEFCLASSBASE_ASSIGN_DECL
#include "engine/CDefClassBase.h"
#pragma optimize("s",on)
// CShoveHaPennyRegionDef::Copy @ 0x004eafc9

class CShoveHaPennyRegionDef { public:
    char pad[0x24];
    unsigned int f28;   // +0x28
    unsigned int f2c;   // +0x2c
    virtual void Copy(const CDefClassBase* src);
};

// base Copy at 0x431f10 -- this in ecx, src pushed (__fastcall). Model as
// __fastcall free fn where ONLY ecx is the this-pointer and src is on the stack.
// Use a real member call to force __fastcall codegen.
struct CBaseDef {
};

void CShoveHaPennyRegionDef::Copy(const CDefClassBase* src)
{((CDefClassBase*)(((CBaseDef*)this)))->operator=(*(CDefClassBase const*)src);
    this->f28 = ((const CShoveHaPennyRegionDef*)src)->f28;
    this->f2c = ((const CShoveHaPennyRegionDef*)src)->f2c;
}