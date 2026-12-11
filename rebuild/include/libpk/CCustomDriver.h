#ifndef FABLE_LIBPK_CCUSTOMDRIVER_H
#define FABLE_LIBPK_CCUSTOMDRIVER_H
#include "engine/LHA_CCustomDrivers.h"
#include "libpk/CSoundPlayParameters.h"
class CScriptHost;
struct CSample {
    virtual ~CSample();
    CScriptHost* m_pHost;
};
struct CDriver : LHA::CDriver {
    CSample* m_pSample;
    CSoundPlayParameters Params;
};
#endif
