#ifndef FABLE_CSAL_OPENAL_BUFFER_H
#define FABLE_CSAL_OPENAL_BUFFER_H
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#include "engine/CodaBufferDesc.h"
class CSalOpenALBuffer {
public:
    CSalOpenALBuffer();
#ifndef FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
    ~CSalOpenALBuffer();
#endif                      // Retail opt-in (R1, rows 0x00C331A0 / 0x00C3C660): retail destroys the member with no call and no unwind state
    int Create(const _CBUFFERDESC&);
    void Release();
#ifdef FABLE_RETAIL_CSALOPENALBUFFER_ISCREATED_INLINE
    // Retail opt-in (CX1_CODAUSE_1; default off): SDK 2.10 inline ?IsCreated@CSalOpenALBuffer@@QBE_NXZ (CODAApi.lib SalBuffer.obj pick-any
    // COMDAT, 7 bytes: the status word's bit 0); CSalBuffer::Use 0x00C3C750 inlines it (`test byte ptr [esi+38h],1`).
    bool IsCreated() const { return (bool)(m_ffStatus & 1); }
#else
    bool IsCreated() const;
#endif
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
#ifdef FABLE_RETAIL_CSALOPENALBUFFER_GETSTEREOID_INLINE
// Opt-in (NFB28 run oal2d_gb, rows 0x00C732F0 / 0x00C73340; add-only): the inline body of GetStereoID. SDK 2.10 CODAApi.lib Release
// SalOpenAL2DVoice.obj emits ?GetStereoID@CSalOpenALBuffer@@QAEHAAI@Z as a COMDAT (57 bytes, the same 22 instructions as retail
// 0x00C732F0) beside ?GetBufferID@CSalOpenAL2DVoice, which inlines it (retail 0x00C73340): an inline member of the SDK header.
inline int CSalOpenALBuffer::GetStereoID(unsigned int& ruiID)
{
    if (m_pDesc->nChannels == 2) {
        ruiID = m_uiBuffer[0];
        return 0;
    }
    int result = 0;
    if (!(m_ffStatus & 2))
        result = MakeStereoBuffer();
    ruiID = m_uiBuffer[1];
    return result;
}
#endif
#endif
#endif
