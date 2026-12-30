#ifndef FABLE_LIBPK_CSTREAMBUFFER_H
#define FABLE_LIBPK_CSTREAMBUFFER_H
#include "rebuild_abi.h"
struct CSoundEventManager;
#ifdef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
class CSoundSample;
#else
struct CSoundSample;
#endif
// Descriptive shared libpk type; see NAMING_EVIDENCE.md for the exhausted name search.
// Layout: native00C262A0 constructs44bytes;00C262E0 attaches sample+00,handle+04.
struct CStreamBuffer {
#if defined(FABLE_RETAIL_LIBPK_LIST_KEYS) && defined(FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33)
    // The keys of the four buffer lists (libpk/CSoundEventLists.h). Retail compares both counters as unsigned numbers (0x00C230C0, 0x00C23220: sbb); the members are long for the rows
    // that count with them.
    struct CSample* const& GetSample() const { return m_pSample; }
    const unsigned long& GetLastUse() const { return reinterpret_cast<const unsigned long&>(m_lastUse); }
    const unsigned long& GetUsers() const { return reinterpret_cast<const unsigned long&>(m_users); }
#endif
#ifdef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
    struct CSample* m_pSample;
#else
    CSoundSample* m_pSample;
#endif
    long m_handle;
#ifdef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
    ~CStreamBuffer();
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    CStreamBuffer();
#endif
    long FinishLoading(CSoundEventManager*,long);
    void Release(CSoundEventManager*);
#ifdef FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
    void AddUsers(CSoundEventManager*,long);
    void RemoveUsers(CSoundEventManager*,long);
    void Attach(CSoundEventManager*,CSample*,long,long);
#endif
#endif
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_GETDATA   // agent DEF68 (run sbuf, row 0x00C26240): add-only opt-in; the default keeps the opaque 0x24-byte tail
    long m_dataSize;                          // +0x08 (the landed CStreamBuffer rows' name: 0x00C262E0 Attach, 0x00C26090 FinishLoading)
    unsigned char OpaqueBufferState[0x20];
#else
#ifdef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#ifdef FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
    long m_dataSize;
    long m_lastUse;
    long m_users;
    unsigned char m_state;
    unsigned char Compressed;
#else
    unsigned char Unrecovered08[0x16-8];
#endif
    signed char LoadSuccess;
#ifdef FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
    unsigned char Unrecovered17;
    CAudioFormat m_format;
#else
    unsigned char Unrecovered17[0x2c-0x17];
#endif
#else
    unsigned char OpaqueBufferState[0x24];
#endif
#endif
    void* GetPoolData(CSoundEventManager* manager);
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_COVERS         // opt-in, declaration only (row 0x00C22080)
    bool Covers(long key);                       // 0x00C26280: whether the users are at least `key`
#endif
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_DATA_ADDRESS   // opt-in, declaration only (row 0x00C271F0): GetData as below, without its opaque tail
    long GetData(CSoundEventManager* manager);   // 0x00C26240
#endif
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_RELEASE_SAMPLE
    void ReleaseSample();                        // 0x00C26060 (NE3, 2026-12-22; descriptive, declaration only)
#endif
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_GETDATA
    long GetData(CSoundEventManager* manager);   // 0x00C26240 (descriptive; the spelling the landed caller 0x00C271F0 binds)
#endif
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CStreamBuffer)==0x2c);
#ifdef FABLE_RETAIL_LIBPK_REQUEST_HANDLERS   // opt-in (kit C_EVENT_LISTS_1, row 0x00C26DE0): the handler with its interface, in place of the one below
#include "libpk/PKCRequestHandlers.h"
#elif defined(FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33)
struct CStreamCompletionHandler {
    virtual void Process(CStreamBuffer*);
    CSoundEventManager* Owner;
};
#endif
#endif
