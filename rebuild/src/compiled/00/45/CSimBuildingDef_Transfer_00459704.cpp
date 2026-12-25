// CSimBuildingDef::Transfer(CPersistContext& context) -- persist Property, WorkSpaces and LiveSpaces
// Leaf: ?Transfer@CSimBuildingDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00459704.
// Name: slot 18 of the class table 0x012350C4; Ego_r.pdb 0x0046916F, FableWin.pdb 0x0191E0DF.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSIMBUILDINGDEF_IMPLICIT_MEMBERS
#define FABLE_RETAIL_CSIMBUILDINGDEF
#include "fable_string.h"
#include "engine/CSimBuildingDef.h"
#pragma optimize("s", on)
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};

void CSimBuildingDef::Transfer(CPersistContext& context)
{
    context.Transfer(Property);
    context.Transfer(WorkSpaces);
    context.Transfer(LiveSpaces);
}
