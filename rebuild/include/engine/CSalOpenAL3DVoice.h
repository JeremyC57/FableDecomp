#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifndef FABLE_ENGINE_CSALOPENAL3DVOICE_H
#define FABLE_ENGINE_CSALOPENAL3DVOICE_H
#include "engine/CSalOpenALVoice.h"
class CCoda3DSource;
// SDK SalOpenALVoice.obj supplies the public method and the original derived type.
class CSalOpenAL3DVoice : public CSalOpenALVoice {
public:
    void CalcParams(const CCoda3DSource*, unsigned int);
};
#endif
#endif
