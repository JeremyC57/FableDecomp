// CGiftDef::Copy(const CDefClassBase* other) -- copy every member of another CGiftDef
// Leaf: ?Copy@CGiftDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E077D.
// Name: slot 19 of the class table 0x0123B8B4; FableWin.pdb 0x01BA89AD (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGIFTDEF_ALLOC
#define FABLE_RETAIL_CGIFTDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CGIFTDEF_RTTI_DECLS
#include "fable_string.h"
#include "engine/CGiftDef.h"
#pragma optimize("s", on)

void CGiftDef::Copy(const CDefClassBase* other)
{
    const CGiftDef& source = *(const CGiftDef*)other;
    CDefClassBase::operator=(source);
    Type = source.Type;
    IsWeddingRing = source.IsWeddingRing;
}
