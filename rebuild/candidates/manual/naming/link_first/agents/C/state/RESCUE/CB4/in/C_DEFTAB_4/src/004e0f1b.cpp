// CDrunkennessDef::Copy(const CDefClassBase* other) -- copy every member of another CDrunkennessDef
// Leaf: ?Copy@CDrunkennessDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0F1B.
// Name: slot 19 of the class table 0x0123CB3C; FableWin.pdb 0x01BB249E (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CDrunkennessDef.h"
#pragma optimize("s", on)

void CDrunkennessDef::Copy(const CDefClassBase* other)
{
    *this = *(const CDrunkennessDef*)other;
}
