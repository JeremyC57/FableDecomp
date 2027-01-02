// CSkeletalMorphDef::Copy(const CDefClassBase* other) -- copies the base and the list SkeletalMorphs of another CSkeletalMorphDef
// Leaf: ?Copy@CSkeletalMorphDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E28B6, 31 bytes, compiled for size.
// Name: Ego_r.pdb and FableWin.pdb; the slot of the class table that the landed constructor 0x004E2895 stores.
// Callees: CDefClassBase::operator= 0x00431F10 and vector<CDefString>::operator= 0x0046078C, both out of line.
// Shape: the two assignments stand in Copy itself. Written as `*this = *other` the compiler makes an assignment of the class and only jumps to it (5 bytes), as in
//   the rows of the classes that have such a function in Fable.exe (0x004DFFBE).
#define FABLE_RETAIL_CSKELETALMORPHDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_string.h"
#include "engine/CSkeletalMorphDef.h"
#pragma optimize("s",on)
void CSkeletalMorphDef::Copy(const CDefClassBase* other)
{
    CDefClassBase::operator=(*other);
    SkeletalMorphs = static_cast<const CSkeletalMorphDef*>(other)->SkeletalMorphs;
}
