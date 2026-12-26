// CClockDef::Copy(const CDefClassBase*) -- assign another definition of this class (slot 19 of the class table 0x01242C34); a jump to the assignment 0x004E4450
// Leaf: ?Copy@CClockDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E444B, 5 bytes.
// Name: Ego_r.pdb 0x00506306, FableWin.pdb 0x01B9ECEE.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLOCKDEF_ASSIGN_DECL
#include "engine/CClockDef.h"

void CClockDef::Copy(const CDefClassBase* other)
{
    *this = *(const CClockDef*)other;
}
