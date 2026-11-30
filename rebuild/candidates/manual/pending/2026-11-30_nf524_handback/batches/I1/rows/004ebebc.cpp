// CCardPositionsDef::Copy(const CDefClassBase*) -- copy every member of another CCardPositionsDef: `*this = *(const CCardPositionsDef*)other;`
// Leaf: ?Copy@CCardPositionsDef@@UAEXPBVCDefClassBase@@@Z
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n17, R520-2 port_onto_header): defined on the real class of engine/CCardPositionsDef.h
//   (FABLE_RETAIL_DEF_CLASS_BASE: slot 19 0x004EBEBC, the Ego_r.pdb / FableWin.pdb spelling), in the form of the landed 0x0046F4EB
//   CSkyDef::Copy. The implicit CCardPositionsDef::operator= expands in place: CParentDefClassBase::operator= 0x00431ED0 then the STLport
//   vector<C2DVector>::operator= 0x0046EABD on Offset (+0x3c). Was ?Copy@CCardPositionsDef@@QAEXPBVCDefClassBase@@@Z (a local pad model,
//   stand-in callees ?BaseCopy@CCardPositionsDef / ?CopySub@SubMember). FABLE_RETAIL_STLP_VECTOR_ASSIGN: the vector operator= declared out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "rebuild_abi.h"
#include "engine/CCardPositionsDef.h"

void CCardPositionsDef::Copy(const CDefClassBase* other)
{
    *this = *(const CCardPositionsDef*)other;
}
