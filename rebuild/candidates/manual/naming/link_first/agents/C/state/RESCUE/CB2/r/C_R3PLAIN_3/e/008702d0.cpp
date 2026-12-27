// CThingComponentSet::CEntry::CEntry()
// Leaf: ??0CEntry@CThingComponentSet@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008702D0.
// Name: FableWin.pdb. Resize 0x00870370 passes this constructor to the array new; 0x00463B30 has it expanded, so it is an inline function.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#include "fable_string.h"
#include "engine/CThingComponentSet.h"
inline CThingComponentSet::CEntry::CEntry() : DriverType(0), Override(false)
{
}

#pragma inline_depth(0)
// The declaration of a local object makes the compiler write the inline constructor out of line.
void CThingComponentSet_CEntry_ConstructOne()
{
    CThingComponentSet::CEntry entry;
}
#pragma inline_depth()
