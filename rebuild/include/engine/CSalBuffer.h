#ifndef FABLE_CSAL_BUFFER_H
#define FABLE_CSAL_BUFFER_H
#ifdef FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CCodaObject.h"
#include "engine/CodaBufferDesc.h"
#include "engine/CSalOpenALBuffer.h"
// Both original GameCODA CodeView records name the second base and count.
// Retail GetDesc returns this+16, immediately after CCodaObject and this count.
class CCodaRefCounter {
    unsigned int m_uiRefCount;
};
class CSalBufferBase : public CCodaObject, public CCodaRefCounter {
public:
    const _CBUFFERDESC& GetDesc() const;
protected:
    _CBUFFERDESC m_Desc;
    unsigned int m_ffStatus;
};
class CSalBuffer : public CSalBufferBase {
#ifdef FABLE_RETAIL_CSALBUFFER_OPENALVOICE_FRIEND
    // Inferred: the native voice reads the private m_OALBuffer directly (CSalOpenALVoice::GetBufferID 0x00C724F0:
    // mov ecx,[eax+30h] on the buffer reference, no accessor call); friendship keeps the proven member access.
    friend class CSalOpenALVoice;
#endif
#ifdef FABLE_RETAIL_CSALBUFFER_USE_PORT30
public:
    int Use();
private:
#endif
#ifdef FABLE_RETAIL_CSALBUFFER_GETOPENALBUFFER
// Opt-in (NFB28 run oal2d_gb, row 0x00C73340; add-only): SDK 2.10 CODAApi.lib Release SalOpenAL2DVoice.obj COMDAT
// ?GetOpenALBuffer@CSalBuffer@@QAEAAVCSalOpenALBuffer@@XZ (lea eax,[ecx+30h] ; ret), inlined by ?GetBufferID@CSalOpenAL2DVoice
// (retail 0x00C7334B add esi,30h).
public:
    CSalOpenALBuffer& GetOpenALBuffer() { return m_OALBuffer; }
private:
#endif
    CSalOpenALBuffer m_OALBuffer;
};
#endif
#endif
