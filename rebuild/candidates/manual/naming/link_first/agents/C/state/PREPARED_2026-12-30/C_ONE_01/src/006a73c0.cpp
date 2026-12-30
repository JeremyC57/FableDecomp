// public: bool __thiscall CThingFilter_IsInCreatureFOV::operator()(class CThing const &) const
// Leaf: ??RCThingFilter_IsInCreatureFOV@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A73C0.
class CThing;
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISTHINGINFOV_DECL
#include "engine/CThingCreatureBase.h"
class CThingFilter_IsInCreatureFOV {
public:
    bool operator()(const CThing& thing) const;
private:
    CThingCreatureBase* SourceCreature;
    bool                IncludeHeadAngle;
};
bool CThingFilter_IsInCreatureFOV::operator()(const CThing& thing) const
{
    return SourceCreature->IsThingInFOV(thing, IncludeHeadAngle);
}
