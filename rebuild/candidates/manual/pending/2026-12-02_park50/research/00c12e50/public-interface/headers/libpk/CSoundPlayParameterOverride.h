#ifndef FABLE_LIBPK_CSOUNDPLAYPARAMETEROVERRIDE_H
#define FABLE_LIBPK_CSOUNDPLAYPARAMETEROVERRIDE_H
#include "rebuild_abi.h"

// The voice override embeds the same 0x14-byte play parameters used by the two StartEvent overloads.
#define FABLE_RETAIL_CSOUNDPLAYPARAMETER_OVERRIDE
#include "libpk/CSoundPlayParameters.h"
struct CSoundPlayParameterOverride {
    unsigned long m_overrides;
    unsigned short m_fadeInMask;
    unsigned short m_groupMask;
    CSoundPlayParameters m_params;
    CSoundPlayParameterOverride();
    void ApplyTo(CSoundPlayParameters&) const;
};
FABLE_STATIC_ASSERT(sizeof(CSoundPlayParameterOverride) == 0x1c);
#endif
