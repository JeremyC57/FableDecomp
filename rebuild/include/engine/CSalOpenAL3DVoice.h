#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifndef FABLE_ENGINE_CSALOPENAL3DVOICE_H
#define FABLE_ENGINE_CSALOPENAL3DVOICE_H
#include "engine/CSalOpenALVoice.h"
class CCoda3DSource;
// SDK SalOpenALVoice.obj supplies the public method and the original derived type.
class CSalOpenAL3DVoice : public CSalOpenALVoice {
public:
    void CalcParams(const CCoda3DSource*, unsigned int);
#ifdef FABLE_RETAIL_CSALOPENAL3DVOICE_IS3D
// Opt-in (NFB28 run oal23, row 0x00C564E0; add-only): SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?Is3D@CSalOpenAL3DVoice@@UBE_NXZ
// (3 bytes, byte-identical to retail 0x00C564E0), the class's only override in ??_7CSalOpenAL3DVoice@@6B@ (retail 0x012B8CC8 slot 5).
// Inline, as the SDK object emits it as a COMDAT beside the vftable. The class declares no constructor and no destructor.
    virtual bool Is3D() const { return true; }
#endif
};
#endif
#endif
