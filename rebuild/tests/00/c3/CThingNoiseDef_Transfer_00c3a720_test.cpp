// Behaviour test for CInstanceFormatChannel's constructor @ 0x00C3A720: the queue is built at the start of the channel, then the mailbox from (channel, 1).
#include <cstdio>
#include <cstddef>
#include <new>
struct CBase_00c1c810 {
    void* m_data;
    CBase_00c1c810();                                    // 0x00C1C810
    ~CBase_00c1c810();                                   // 0x00C1C820
};
struct CScriptEntry_00c39450 : CBase_00c1c810 { unsigned char _pad[0x14]; void* m_pFirst; void* m_member; CScriptEntry_00c39450(void* first, void* second); };   // 0x00C39450

struct CSlotTable_00c39f10 {                             // 0x14 bytes, vtable 0x012B5494
    virtual void v00();
    unsigned long m_slots[3];
    unsigned long m_count;
    CSlotTable_00c39f10();                               // 0x00C39F10
};

struct CInstanceFormatChannel {          // 0x34
    CSlotTable_00c39f10 m_head;                       // +0x00
    CScriptEntry_00c39450 m_entry;                       // +0x14
    CInstanceFormatChannel();
    ~CInstanceFormatChannel();                                 // 0x00C39BF0
};

static int g_order = 0, g_queue = 0, g_entry = 0, g_fails = 0;
static void* g_queueThis = 0;
static void* g_entryThis = 0;
CBase_00c1c810::CBase_00c1c810() { m_data = 0; }
CBase_00c1c810::~CBase_00c1c810() { }
CSlotTable_00c39f10::CSlotTable_00c39f10() { g_queue = ++g_order; g_queueThis = this; }
void CSlotTable_00c39f10::v00() { }
CScriptEntry_00c39450::CScriptEntry_00c39450(void* first, void* second)
{
    g_entry = ++g_order;
    g_entryThis = this;
    m_pFirst = first;
    m_member = second;
}

// The row's object is the whole unit of 0x00C39130: its other callees only have to link; none of them runs in this test.
CInstanceFormatChannel::~CInstanceFormatChannel() { }
struct CUnprovenBase_00c39d30 { CUnprovenBase_00c39d30(); }; CUnprovenBase_00c39d30::CUnprovenBase_00c39d30() { }
struct CScriptEntry_00c39290 { CScriptEntry_00c39290(void*, void*); }; CScriptEntry_00c39290::CScriptEntry_00c39290(void*, void*) { }
struct CInstanceFinalChannel { ~CInstanceFinalChannel(); }; CInstanceFinalChannel::~CInstanceFinalChannel() { }
struct CSlotTable_00c3a110 { CSlotTable_00c3a110(); }; CSlotTable_00c3a110::CSlotTable_00c3a110() { }
struct CScriptEntry_00c39610 { CScriptEntry_00c39610(void*, void*); }; CScriptEntry_00c39610::CScriptEntry_00c39610(void*, void*) { }
struct CInstanceFrameChannel { ~CInstanceFrameChannel(); }; CInstanceFrameChannel::~CInstanceFrameChannel() { }
struct CSlotTable_00c3a310 { CSlotTable_00c3a310(); }; CSlotTable_00c3a310::CSlotTable_00c3a310() { }
struct CScriptEntry_00c397d0 { CScriptEntry_00c397d0(void*, void*); }; CScriptEntry_00c397d0::CScriptEntry_00c397d0(void*, void*) { }
struct CInstanceStartChannel { ~CInstanceStartChannel(); }; CInstanceStartChannel::~CInstanceStartChannel() { }
struct CUnprovenBase_00c3a520 { CUnprovenBase_00c3a520(); }; CUnprovenBase_00c3a520::CUnprovenBase_00c3a520() { }
struct CScriptEntry_00c39990 { CScriptEntry_00c39990(void*, void*); }; CScriptEntry_00c39990::CScriptEntry_00c39990(void*, void*) { }
struct CInstanceStopChannel { ~CInstanceStopChannel(); }; CInstanceStopChannel::~CInstanceStopChannel() { }
struct CASyncDecoder { CASyncDecoder(); ~CASyncDecoder(); }; CASyncDecoder::CASyncDecoder() { } CASyncDecoder::~CASyncDecoder() { }
struct CInterpolatedFloat { CInterpolatedFloat(float, float); }; CInterpolatedFloat::CInterpolatedFloat(float, float) { }

int main()
{
    static void* storage[64];
    CInstanceFormatChannel* channel = new (storage) CInstanceFormatChannel;
    if ((void*)channel != (void*)storage || g_queue != 1 || g_entry != 2) ++g_fails;
    if (g_queueThis != (void*)&channel->m_head || g_entryThis != (void*)&channel->m_entry) ++g_fails;
    if (channel->m_entry.m_pFirst != (void*)channel || channel->m_entry.m_member != (void*)1) ++g_fails;
    std::printf(g_fails ? "00c3a720_TEST FAIL\n" : "00c3a720_TEST PASS\n");
    return g_fails ? 1 : 0;
}
