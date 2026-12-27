// NParticleEngine::CParticleDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>&) -- one empty record per entry, each with its index and its bank
// Leaf: ?NotifyBankSize@CParticleDataBank@NParticleEngine@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF16E0, 91 bytes, `ret 8` (the second argument is not read). Slot 10 of class table 0x0129F38C.
// Callees: vector<CParticleEmitterInfo>::resize(size, value) 0x00AF2170 (the one-argument resize 0x00AF2200 stands in place).
// Shape: the record is reached once per pass through a reference; Index is stored before Bank.
// Class (account C, 2026-12-27): engine/NParticleEngine_CParticleDataBank.h (was a local model).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NParticleEngine_CParticleDataBank.h"

namespace NParticleEngine {

void CParticleDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>&)
{
    ParticleEmitters.resize(size);
    for (unsigned long i = 0; i < size; ++i) {
        CParticleEmitterInfo& info = ParticleEmitters[i];
        info.Index = i;
        info.Bank = this;
    }
}
}
