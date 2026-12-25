// CPrizeScoreDef::Transfer(CPersistContext&) -- persist the two members: Score, then Mult
// Leaf: ?Transfer@CPrizeScoreDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EAC7B, thiscall, `ret 4`; slot 18 of the class table 0x012437D4. Name: Ego_r.pdb 0x004FBEFE, FableWin.pdb 0x01C2E8AD.
// Callees: CPersistContext::Transfer<float> 0x00431061, CPersistContext::Transfer<long> 0x00431102.
#define FABLE_RETAIL_DEF_CLASS_BASE
#pragma optimize("s", on)
#include "engine/CPrizeScoreDef.h"
class CPersistContext { public:
    template <class T> void Transfer(T& value);
};
void CPrizeScoreDef::Transfer(CPersistContext& context)
{
    context.Transfer(Score);
    context.Transfer(Mult);
}
