// Leaf: ?Copy@CThingSwitchDef@@UAEXPBVCDefClassBase@@@Z
// Size mode: 0x004644FA is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTHINGBASEDEF_ASSIGN_DECL
#include "engine/CThingBaseDef.h"
class CDefClassBase;

class CThingSwitchDef { public:
    char pad[0x6c];
    int f70;
    // base-class copy at 0x463950; member => thiscall(this, src)
    virtual void Copy(const class CDefClassBase*);
};

void CThingSwitchDef::Copy(const class CDefClassBase* src)
{
    CThingSwitchDef* self = this;
    ((CThingBaseDef*)self)->operator=(*(CThingBaseDef const*)src);
    self->f70 = ((const CThingSwitchDef*)src)->f70;
}
// Flatten route (flatten_pilot v6, NF335): CThingSwitchDef_Copy -> CThingSwitchDef::Copy, the RTTI-placed PDB member; class model: the row's local class model.
