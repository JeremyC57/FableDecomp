// Empty member hook. __fastcall this=ecx.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

void CParticleDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, unsigned long, CDataOutputStream&, CDataOutputStream&)
{
}
}
