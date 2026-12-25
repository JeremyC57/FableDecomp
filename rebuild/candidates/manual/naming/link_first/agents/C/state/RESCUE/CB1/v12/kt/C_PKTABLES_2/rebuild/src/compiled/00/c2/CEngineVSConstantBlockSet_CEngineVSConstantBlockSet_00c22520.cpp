// CSoundEventSet::~CSoundEventSet() -- written by the compiler: destroys the members in reverse order (the lists, the node pools, the pools of groups, playbacks and events)
// Leaf: ??1CSoundEventSet@@QAE@XZ
// Flags: /EHsc
// Layout: no class table of its own; at least 0x338 bytes. Lists of 0x30 bytes (their container stands at +8, destructor 0x00C19250), node pools of 0x18 bytes
// (destructor 0x00C22A00) and the three object pools (0x00C23BA0, 0x00C23FE0, 0x00C24240). The members are named as in libpk/CSoundEventSet.h.
// Shape: retail writes no EH state before the bank arrays' destructor calls: that dtor is declared throw() (VC7.1 skips the
// state store for a no-throw member destructor); every other member updates the state.
// Binder port (NFB16 pkctr, 2026-12-08): the tree member is the shared libpk/PKCTRRedblackTree.h class (was a local
//   non-virtual model of the same name); its out-of-line destructor 0x00C19250 is called directly as ??1PKCTRRedblackTree@@UAE@XZ
//   (was ??1PKCTRRedblackTree@@QAE@XZ).
// Binder port (advisor kit r15, RULINGS 0x00C22A00 family kit): the seven 0x18-byte bank arrays are the shared libpk/PKCFrallocStatic.h
//   node pools (was a local CBankArray model); their destructor 0x00C22A00 is ??1?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@XZ (was
//   ??1CBankArray@@QAE@XZ), the throw() specialisation the header declares under FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32.
// Pools (NE3, 2026-12-22): the event, playback and group pools are the shared PKCFrallocStatic<T> (were CVtable_012b3a94, _012b3a9c and _012b3aa4).
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"   // the seven node pools: ~PKCFrallocStatic<PKCTRRedblackNode> 0x00C22A00, declared throw()
struct CSoundEvent;
struct CCodaPlayback;                          // libpk/CCodaPlayback.h
class CSoundEventGroup;
#include "libpk/CSoundEventLists.h"
struct CSoundEventSet {
    CPooledResourceList List;
    PKCFrallocStatic<CSoundEvent> m_events;             // ~ 0x00C23BA0
    PKCFrallocStatic<PKCTRRedblackNode> m_table48;
    PKCFrallocStatic<PKCTRRedblackNode> m_table60;
    PKCFrallocStatic<PKCTRRedblackNode> m_table78;
    PKCFrallocStatic<PKCTRRedblackNode> m_table90;
    PKCFrallocStatic<PKCTRRedblackNode> m_tableA8;
    PKCFrallocStatic<PKCTRRedblackNode> m_tableC0;
    CSoundControlList m_viewD8;
    CEventSampleList m_view108;
    CEventPriorityList m_view138;
    CEventPriorityList m_view168;
    CEventPriorityList m_view198;
    CListeningEventList m_view1C8;
    PKCFrallocStatic<CCodaPlayback> m_playbacks;           // ~ 0x00C23FE0
    PKCFrallocStatic<PKCTRRedblackNode> m_table210;
    CPlaybackPriorityList m_view228;
    CCachedBufferList m_tree258;
    CIdleBufferList m_tree288;
    CBusyBufferList m_tree2B8;
    CLoadingBufferList m_tree2E8;
    PKCFrallocStatic<CSoundEventGroup> m_eventGroups;        // ~ 0x00C24240
    long m_330;
    PKCHandleBasedMemoryPool Pool;                       // the set's pool, destructor 0x00C287E0
    ~CSoundEventSet();
};
CSoundEventSet::~CSoundEventSet()
{
}