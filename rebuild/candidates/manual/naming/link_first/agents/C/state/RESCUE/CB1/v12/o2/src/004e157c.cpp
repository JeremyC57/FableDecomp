// CCarriedReadableDef::Copy(const CDefClassBase*) -- copies the base part and the two strings
// Leaf: ?Copy@CCarriedReadableDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E157C, 31 bytes, compiled for size, slot 19 of the class table 0x0123DB94 (RTTI .?AVCCarriedReadableDef@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callee: CDefClassBase::operator= 0x00431F10.
// Shape: the sister rows write `*this = *other`. Here VC7.1 calls the compiler's operator= for that line (a 5-byte jump); Fable.exe has the copies in place, so they are written out.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRIEDREADABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCARRIEDREADABLEDEF_TYPED
#include "engine/CCarriedReadableDef.h"
#pragma optimize("s", on)

void CCarriedReadableDef::Copy(const CDefClassBase* other)
{
    const CCarriedReadableDef* source = static_cast<const CCarriedReadableDef*>(other);
    CDefClassBase::operator=(*source);
    TitleTextTag = source->TitleTextTag;
    BodyTextTag = source->BodyTextTag;
}
