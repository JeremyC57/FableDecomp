// CTeleporterDef::Transfer(CPersistContext& context) -- persist Radius, ActiveEffect and ActiveByProximity
// Leaf: ?Transfer@CTeleporterDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DEF0F.
// Name: slot 18 of the class table 0x0123D834; Ego_r.pdb 0x004F94C1, FableWin.pdb 0x01BB9142.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTeleporterDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CTeleporterDef::Transfer(CPersistContext& context)
{
    context.Transfer(Radius);
    context.Transfer(ActiveEffect);
    context.Transfer(ActiveByProximity);
}
