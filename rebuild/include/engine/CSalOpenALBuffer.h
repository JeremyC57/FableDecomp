#ifndef FABLE_CSAL_OPENAL_BUFFER_H
#define FABLE_CSAL_OPENAL_BUFFER_H
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#include "engine/CodaBufferDesc.h"
class CSalOpenALBuffer {
public:
    CSalOpenALBuffer();
    ~CSalOpenALBuffer();
    int Create(const _CBUFFERDESC&);
    void Release();
    bool IsCreated() const;
    int SetLocalDesc(const _CBUFFERDESC&);
#ifdef FABLE_RETAIL_CSALOPENALBUFFER_GETID_INLINE
    // Inferred: inline in the SDK header -- CSalOpenALVoice::GetBufferID 0x00C724F0 reads m_uiBuffer[0] (+0x30 of the
    // CSalBuffer) with no call.
    unsigned int GetID() const { return m_uiBuffer[0]; }
#else
    unsigned int GetID() const;
#endif
    int GetStereoID(unsigned int&);
private:
    int MakeStereoBuffer();
    unsigned int m_uiBuffer[2];
    unsigned int m_ffStatus;
    _CBUFFERDESC* m_pDesc;
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CSalOpenALBuffer) == 0x10);
#endif
#endif
