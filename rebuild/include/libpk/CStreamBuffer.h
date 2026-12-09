#ifndef FABLE_LIBPK_CSTREAMBUFFER_H
#define FABLE_LIBPK_CSTREAMBUFFER_H
#include "rebuild_abi.h"
struct CSoundEventManager;
struct CSoundSample;
// Descriptive shared libpk type; see NAMING_EVIDENCE.md for the exhausted name search.
// Layout: native00C262A0 constructs44bytes;00C262E0 attaches sample+00,handle+04.
struct CStreamBuffer {
    CSoundSample* m_pSample;
    long m_handle;
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_GETDATA   // agent DEF68 (run sbuf, row 0x00C26240): add-only opt-in; the default keeps the opaque 0x24-byte tail
    long m_dataSize;                          // +0x08 (the landed CStreamBuffer rows' name: 0x00C262E0 Attach, 0x00C26090 FinishLoading)
    unsigned char OpaqueBufferState[0x20];
#else
    unsigned char OpaqueBufferState[0x24];
#endif
    void* GetPoolData(CSoundEventManager* manager);
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_GETDATA
    long GetData(CSoundEventManager* manager);   // 0x00C26240 (descriptive; the spelling the landed caller 0x00C271F0 binds)
#endif
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CStreamBuffer)==0x2c);
#endif
