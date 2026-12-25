#ifndef FABLE_ENGINE_CBLURREDATTITUDESDEF_H
#define FABLE_ENGINE_CBLURREDATTITUDESDEF_H
#ifdef FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionAttitudeType.h"
#ifdef FABLE_RETAIL_STLP_VECTOR_EOPINIONATTITUDETYPE_DTOR_SIZE_BODY
// Opt-in (home 0x00472033). Fidelity: scaffolding, not retail; retail kept the jump to ~_Vector_base 0x00472038 from a size-optimised TU.
// STLport's own body under optimize("s"), so a row's pick-any copy equals its home. No row-head optimize pragma before this include.
#pragma optimize("s", on)
#pragma inline_depth(0)
namespace std { template<> inline vector<EOpinionAttitudeType>::~vector() { _Destroy(this->_M_start,this->_M_finish); } }
#pragma inline_depth(8)
#pragma optimize("", on)
#endif
class CBlurredAttitudesDef : public CParentDefClassBase {
public:
#ifndef FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR
    CBlurredAttitudesDef();
#endif
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    std::vector<EOpinionAttitudeType> Attitudes;
};
// R1 opt-in (agent DEF14, 2026-12-06, def13_ctl ruling 3, row 0x0067D6B0): Ego_r.pdb and FableWin.pdb mark the default ctor compiler-generated;
//   FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR hides the declaration above for rows that need the implicit (inline) ctor. Assert pinned.
FABLE_STATIC_ASSERT_AT(16, sizeof(CBlurredAttitudesDef) == 0x48);
#endif
#endif
