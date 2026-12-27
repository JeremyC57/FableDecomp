// Constant-return member: returns 0x6f. __fastcall this=ecx.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

unsigned long CParticleDataBank::GetDataFormatVersion()
{
    return 111;
}
}
