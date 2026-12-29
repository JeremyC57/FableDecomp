// CBlurredAttitudesDef::Copy(const CDefClassBase* source) -- the virtual def copy: memberwise assignment from the source cast to this class
// Leaf: ?Copy@CBlurredAttitudesDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067C980, length 61 bytes.
// Callees: CDefClassBase::operator= @ 0x00431F10, the operator= of the pair vector of SubDefInfoMap @ 0x00431F90 on the packed member at +0x29,
// std::vector<EOpinionAttitudeType>::operator= @ 0x00471E44 on Attitudes at +0x3c.
// Same body as operator= @ 0x0067C490 without the `mov eax,esi`: `*this = *source` with the compiler's operator= of the class (engine/CBlurredAttitudesDef.h)
// expanded in place; the void virtual Copy does not return `this`. Slot 19 of the class table 0x0125B8AC.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CBlurredAttitudesDef.h"

void CBlurredAttitudesDef::Copy(const CDefClassBase* source)
{
    *this = *static_cast<const CBlurredAttitudesDef*>(source);
}
