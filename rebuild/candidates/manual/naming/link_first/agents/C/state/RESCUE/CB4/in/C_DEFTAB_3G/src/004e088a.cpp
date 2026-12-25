// CExperienceDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CExperienceDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E088A.
// Name: slot 20 of the class table 0x01242104; FableWin.pdb 0x01BA97F0 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEXPERIENCEDEF_PASS22
#define FABLE_RETAIL_CEXPERIENCEDEF_ALLOC
#define FABLE_RETAIL_CEXPERIENCEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CExperienceDef.h"
#pragma optimize("s", on)

unsigned long CExperienceDef::GetSizeofClass()
{
    return sizeof(CExperienceDef);
}
