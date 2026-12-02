#ifndef FABLE_LIBPK_CDRIVER_H
#define FABLE_LIBPK_CDRIVER_H
#define FABLE_RETAIL_DRIVER_START_EVENT
#include "libpk/CSoundPlayParameters.h"

// The driver's StartEvent overload forwards the sample and embedded play settings.
struct CDriver {
    long m_kind;
    long m_sample;
    CSoundPlayParameters m_params;
};
#endif
