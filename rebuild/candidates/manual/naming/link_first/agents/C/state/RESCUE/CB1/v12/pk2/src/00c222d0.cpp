// CSoundEventSet::CSoundEventSet(long eventCount, long playbackCount, long poolSize) -- EH-framed constructor of the libpk sound event set: the keyed tree at +0, the per-event tables sized from the event count (the first one twice over), their five index views, the group tables, four more keyed trees, the event-slot table, then the handle pool initialised for the pool size
// Leaf: ??0CSoundEventSet@@QAE@JJJ@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C222D0, 583 bytes, thiscall `ret 0Ch`, /EHsc (EH states 0..0x1b).
// Identity: libpk sound event set (landed caller CSoundEventManager ctor 0x00C11D00 constructs it at +0x2c).
// Callees: PKCTRRedblackTree 0x00C194F0 inside five inline keyed-tree wrappers (vtables 0x012B3EC8, 0x012B3BA8, 0x012B3860,
//   0x012B38A8, 0x012B38F0), the table / view ctors, PKCHandleBasedMemoryPool 0x00C28AE0 + Initialise 0x00C28240.
// Shape: one init-list entry per member, the pool initialised in the body.
// Pools and lists (NE3, 2026-12-22): the pools are the shared PKCFrallocStatic<T> (were CTable_00c239b0, _00c23c10, _00c23e00 and _00c24050); the lists over the node pools take the names of their
//   landed constructors 0x00C252D0, 0x00C25370, 0x00C25410, 0x00C25460 and 0x00C254B0 (were CView_<address>). The list classes stay local, as they were, until the kits of their class tables land.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"
#include "libpk/PKCFrallocStatic.h"

#include "libpk/CSoundEventLists.h"

struct CSoundEventSet {
    CPooledResourceList m_eventTree;                  // +0x000
    PKCFrallocStatic<CSoundEvent>  m_events;                     // +0x030
    PKCFrallocStatic<PKCTRRedblackNode>  m_table48;                    // +0x048 (2 x events)
    PKCFrallocStatic<PKCTRRedblackNode>  m_table60;                    // +0x060
    PKCFrallocStatic<PKCTRRedblackNode>  m_table78;                    // +0x078
    PKCFrallocStatic<PKCTRRedblackNode>  m_table90;                    // +0x090
    PKCFrallocStatic<PKCTRRedblackNode>  m_tableA8;                    // +0x0a8
    PKCFrallocStatic<PKCTRRedblackNode>  m_tableC0;                    // +0x0c0
    CSoundControlList   m_viewD8;                     // +0x0d8 over +0x48
    CEventSampleList   m_view108;                    // +0x108 over +0x60
    CEventPriorityList   m_view138;                    // +0x138 over +0x78
    CEventPriorityList   m_view168;                    // +0x168 over +0x90
    CEventPriorityList   m_view198;                    // +0x198 over +0xa8
    CListeningEventList   m_view1C8;                    // +0x1c8 over +0xc0
    PKCFrallocStatic<CCodaPlayback>  m_playbacks;                     // +0x1f8
    PKCFrallocStatic<PKCTRRedblackNode>  m_table210;                   // +0x210
    CPlaybackPriorityList   m_view228;                    // +0x228 over +0x210
    CCachedBufferList m_tree258;                    // +0x258
    CIdleBufferList m_tree288;                    // +0x288
    CBusyBufferList m_tree2B8;                    // +0x2b8
    CLoadingBufferList m_tree2E8;                    // +0x2e8
    PKCFrallocStatic<CSoundEventGroup>  m_eventGroups;                      // +0x318
    long             m_330;                        // +0x330
    PKCHandleBasedMemoryPool m_pool;        // +0x334
    CSoundEventSet(long eventCount, long playbackCount, long poolSize);
};

CSoundEventSet::CSoundEventSet(long eventCount, long playbackCount, long poolSize)
    : m_eventTree(0),
      m_events(eventCount),
      m_table48(eventCount * 2),
      m_table60(eventCount),
      m_table78(eventCount),
      m_table90(eventCount),
      m_tableA8(eventCount),
      m_tableC0(eventCount),
      m_viewD8(reinterpret_cast<PKCTRAllocator*>(&m_table48)),
      m_view108(reinterpret_cast<PKCTRAllocator*>(&m_table60)),
      m_view138(reinterpret_cast<PKCTRAllocator*>(&m_table78)),
      m_view168(reinterpret_cast<PKCTRAllocator*>(&m_table90)),
      m_view198(reinterpret_cast<PKCTRAllocator*>(&m_tableA8)),
      m_view1C8(reinterpret_cast<PKCTRAllocator*>(&m_tableC0)),
      m_playbacks(playbackCount),
      m_table210(playbackCount),
      m_view228(reinterpret_cast<PKCTRAllocator*>(&m_table210)),
      m_tree258(0),
      m_tree288(0),
      m_tree2B8(0),
      m_tree2E8(0),
      m_eventGroups(eventCount),
      m_330(0)
{
    m_pool.Initialise(poolSize, 0);
}
