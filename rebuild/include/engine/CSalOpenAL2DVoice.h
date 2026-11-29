#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifndef FABLE_ENGINE_CSALOPENAL2DVOICE_H
#define FABLE_ENGINE_CSALOPENAL2DVOICE_H
#include "engine/CSalOpenALVoice.h"
class CCoda2DSource;
// SDK SalOpenALVoice.obj supplies the public method and the original derived type.
class CSalOpenAL2DVoice : public CSalOpenALVoice {
public:
    void CalcParams(const CCoda2DSource*, unsigned int);
};
#endif
#endif
