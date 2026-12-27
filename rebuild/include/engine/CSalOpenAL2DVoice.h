#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifndef FABLE_ENGINE_CSALOPENAL2DVOICE_H
#define FABLE_ENGINE_CSALOPENAL2DVOICE_H
#include "engine/CSalOpenALVoice.h"
class CCoda2DSource;
// SDK SalOpenALVoice.obj supplies the public method and the original derived type.
class CSalOpenAL2DVoice : public CSalOpenALVoice {
public:
#ifdef FABLE_RETAIL_CSALOPENAL2DVOICE_INLINE_CTOR
    CSalOpenAL2DVoice() { }        // 0x00C56810; opt-in: the GameCODA library flags it as compiler-generated, no PDB of the game has the class; the constructor is written out
#endif
    void CalcParams(const CCoda2DSource*, unsigned int);
#ifdef FABLE_RETAIL_CSALOPENAL2DVOICE_GETBUFFERID
// Opt-in (NFB28 run oal23; add-only, declaration only): SDK 2.10 CODAApi.lib Release SalOpenAL2DVoice.obj
// ?GetBufferID@CSalOpenAL2DVoice@@MAEHAAVCSalBuffer@@AAI@Z, the class's only override in ??_7CSalOpenAL2DVoice@@6B@ (retail 0x012B8D48
// slot 19 -> 0x00C73340). Needs FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31 (the base declaration). No destructor.
protected:
    virtual int GetBufferID(CSalBuffer&, unsigned int&);
#endif
};
#endif
#endif
