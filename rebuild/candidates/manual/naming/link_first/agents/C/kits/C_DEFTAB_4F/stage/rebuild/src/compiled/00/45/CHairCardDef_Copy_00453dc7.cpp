// CHairCardDef::Copy(const CDefClassBase* other) -- copy every member of another CHairCardDef
// Leaf: ?Copy@CHairCardDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453DC7.
// Name: slot 19 of the class table 0x0123241C; FableWin.pdb 0x0194C27D (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CHAIRCARDDEF_ALLOC
#define FABLE_RETAIL_CHAIRCARDDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CHAIRCARDDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CHairCardDef.h"
#pragma optimize("s", on)

void CHairCardDef::Copy(const CDefClassBase* other)
{
    const CHairCardDef& source = *(const CHairCardDef*)other;
    CDefClassBase::operator=(source);
    HairObject = source.HairObject;
}
