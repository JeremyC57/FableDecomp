// CSoundThemeDef::Copy(const CDefClassBase* other) -- a copy of the other sound theme definition
// Leaf: ?Copy@CSoundThemeDef@@UAEXPBVCDefClassBase@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0045C549, 5 bytes.
// A jump to CSoundThemeDef::operator= 0x0045C54E.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSOUNDTHEMEDEF_PASS22
#define FABLE_RETAIL_CSOUNDTHEMEDEF_COPY
#include "fable_string.h"
#include "engine/CSoundThemeDef.h"

void CSoundThemeDef::Copy(const CDefClassBase* other)
{
    *this = *(const CSoundThemeDef*)other;
}
