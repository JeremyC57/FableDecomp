#ifndef FABLE_LIBPK_CSOUNDEVENTSET_H
#define FABLE_LIBPK_CSOUNDEVENTSET_H
#include "libpk/PKCTRList.h"
#ifdef FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#include "libpk/PKCFrallocStatic.h"
class CSoundEventGroup;
struct CSoundEventGroupList : PKCTRList<CSoundEventGroup> {
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
};
#endif
#ifdef FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#include "libpk/PKCFrallocStatic.h"
struct CCodaPlayback;                      // libpk/CCodaPlayback.h (was libpk/CPlaybackSlot.h, a second model of the same 0x2C-byte class)
#endif
#include "libpk/CSoundEventList.h"
#ifdef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
struct CSample;
struct CWaitingForDataList : PKCTRList<CSoundEvent> {
    CWaitingForDataList();
    virtual int IsEqual(const void*,const void*) const;
    virtual int IsLess(const void*,const void*) const;
    virtual int IsKeyEqual(const void*,const void*) const;
    virtual int IsKeyLess(const void*,const void*) const;
    virtual void TransferAllFrom(CWaitingForDataList*);
    virtual CSoundEvent* FindBySample(CSample**);
};
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#include "libpk/PKCFrallocStatic.h"
#if defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT) || defined(FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG)
struct CSoundEvent;
#else
class CSoundEvent;
#endif
#endif
#include "libpk/PKCHandleBasedMemoryPool.h"
class CPooledResource;
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#if defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT) || defined(FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG)
struct CSoundEvent;
#else
class CSoundEvent;
#endif
#endif
struct CSoundEventManager;
#ifdef FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
struct CStreamBuffer;
struct CStreamBufferQueue : PKCTRList<CStreamBuffer> {
    CStreamBufferQueue();
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    virtual void TransferAllFrom(CStreamBufferQueue*);
    virtual CStreamBuffer* FindBySample(CSample**);
#endif
    virtual int IsEqual(const void*,const void*) const;
    virtual int IsLess(const void*,const void*) const;
    virtual int IsKeyEqual(const void*,const void*) const;
    virtual int IsKeyLess(const void*,const void*) const;
    unsigned char Unrecovered08[0x28];
};
#endif
// Native C22100's receiver is manager+2c and its pool is receiver+334.
// Native C26560 dispatches Add at receiver slot9; same genuine shared list protocol.
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
// R-NFB21-1 opt-in (run sndown, rows 0x00C13470 / 0x00C11D00): retail's set is a NON-polymorphic aggregate whose first MEMBER is the
// comparator list (vtable 0x012B3EC8), not a class derived from it:
//   - ~CSoundEventSet 0x00C22520 has no vptr store at entry; its only [this] stores are the tail pair 0x012B3EC8 / 0x012B1AB0 around the
//     +8 tree destructor, the inlined teardown of the first sub-object, after the members at +0x30..+0x334;
//   - the ctor 0x00C222D0 stores only 0x012B3EC8;
//   - slot 4 of 0x012B3EC8 is the list's own ??_G 0x00C25640, which calls only the 0x30-byte list destructor 0x00C25280.
// So the set's ctor / dtor are QAE (??0CSoundEventSet@@QAE@MMM@Z, ??1CSoundEventSet@@QAE@XZ, the landed spellings). The default branch
// below models the list as a base instead (debt: flipping it is a later, non-add-only change). Declarations only; the list class keeps
// its landed stand-in name (??_7CVtable_012b3ec8@@6B@, ??1CVtable_012b3ec8 0x00C25280).
#include "rebuild_abi.h"
#include <stddef.h>
#ifdef FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"
#ifdef FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
struct CSoundEvent;
#else
class CSoundEvent;
#endif
class CUnprovenListItem_012b3938;
struct CVtable_012b3ec8 : PKCTRList<CUnprovenListItem_012b3938> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b3938>*);
    virtual CUnprovenListItem_012b3938* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3ec8() : PKCTRList<CUnprovenListItem_012b3938>(&m_tree), m_tree(0) { }
    virtual ~CVtable_012b3ec8() { }
};
class CUnprovenListItem_012b3978;
struct CVtable_012b3f10 : PKCTRList<CUnprovenListItem_012b3978> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b3978>*);
    virtual CUnprovenListItem_012b3978* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3f10(void* allocator);
    virtual ~CVtable_012b3f10() { }
};
class CUnprovenListItem_012b39b8;
struct CVtable_012b3f58 : PKCTRList<CUnprovenListItem_012b39b8> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*);
    virtual CUnprovenListItem_012b39b8* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3f58(void* allocator);
    virtual ~CVtable_012b3f58() { }
};
class CUnprovenListItem_012b39b8;
struct CVtable_012b3ac8 : PKCTRList<CUnprovenListItem_012b39b8> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*);
    virtual CUnprovenListItem_012b39b8* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3ac8(void* allocator);
    virtual ~CVtable_012b3ac8() { }
};
class CUnprovenListItem_012b39b8;
struct CVtable_012b3b10 : PKCTRList<CUnprovenListItem_012b39b8> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b39b8>*);
    virtual CUnprovenListItem_012b39b8* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3b10(void* allocator);
    virtual ~CVtable_012b3b10() { }
};
class CUnprovenListItem_012b39f8;
struct CVtable_012b3b58 : PKCTRList<CUnprovenListItem_012b39f8> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b39f8>*);
    virtual CUnprovenListItem_012b39f8* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3b58(void* allocator);
    virtual ~CVtable_012b3b58() { }
};
class CUnprovenListItem_012b3a38;
struct CVtable_012b3ba8 : PKCTRList<CUnprovenListItem_012b3a38> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*);
    virtual CUnprovenListItem_012b3a38* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3ba8() : PKCTRList<CUnprovenListItem_012b3a38>(&m_tree), m_tree(0) { }
    virtual ~CVtable_012b3ba8() { }
};
class CUnprovenListItem_012b3a38;
struct CVtable_012b3860 : PKCTRList<CUnprovenListItem_012b3a38> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*);
    virtual CUnprovenListItem_012b3a38* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b3860() : PKCTRList<CUnprovenListItem_012b3a38>(&m_tree), m_tree(0) { }
    virtual ~CVtable_012b3860() { }
};
class CUnprovenListItem_012b3a38;
struct CVtable_012b38a8 : PKCTRList<CUnprovenListItem_012b3a38> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*);
    virtual CUnprovenListItem_012b3a38* FindByKey(const void* key);
    PKCTRRedblackTree m_tree;
    CVtable_012b38a8() : PKCTRList<CUnprovenListItem_012b3a38>(&m_tree), m_tree(0) { }
    virtual ~CVtable_012b38a8() { }
};
class CUnprovenListItem_012b3a38;
struct CVtable_012b38f0 : PKCTRList<CUnprovenListItem_012b3a38> {
    virtual int IsEqual(const void*, const void*) const;
    virtual int IsLess(const void*, const void*) const;
    virtual int IsKeyEqual(const void*, const void*) const;
    virtual int IsKeyLess(const void*, const void*) const;
    virtual void TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>*);
    PKCTRRedblackTree m_tree;
    CVtable_012b38f0() : PKCTRList<CUnprovenListItem_012b3a38>(&m_tree), m_tree(0) { }
    virtual ~CVtable_012b38f0() { }
};

struct CCodaPlayback;
class CSoundEventGroup;
struct CSoundEventSet {
    CVtable_012b3ec8 List;                  // +0x000
    PKCFrallocStatic<CSoundEvent> m_events;                     // +0x030
    PKCFrallocStatic<PKCTRRedblackNode>  m_table48;                    // +0x048 (2 x events)
    PKCFrallocStatic<PKCTRRedblackNode>  m_table60;                    // +0x060
    PKCFrallocStatic<PKCTRRedblackNode>  m_table78;                    // +0x078
    PKCFrallocStatic<PKCTRRedblackNode>  m_table90;                    // +0x090
    PKCFrallocStatic<PKCTRRedblackNode>  m_tableA8;                    // +0x0a8
    PKCFrallocStatic<PKCTRRedblackNode>  m_tableC0;                    // +0x0c0
    CVtable_012b3f10   m_viewD8;                     // +0x0d8 over +0x48
    CVtable_012b3f58   m_view108;                    // +0x108 over +0x60
    CVtable_012b3ac8   m_view138;                    // +0x138 over +0x78
    CVtable_012b3ac8   m_view168;                    // +0x168 over +0x90
    CVtable_012b3ac8   m_view198;                    // +0x198 over +0xa8
    CVtable_012b3b10   m_view1C8;                    // +0x1c8 over +0xc0
    PKCFrallocStatic<CCodaPlayback>  m_playbacks;                     // +0x1f8
    PKCFrallocStatic<PKCTRRedblackNode>  m_table210;                   // +0x210
    CVtable_012b3b58   m_view228;                    // +0x228 over +0x210
    CVtable_012b3ba8 m_tree258;                    // +0x258
    CVtable_012b3860 m_tree288;                    // +0x288
    CVtable_012b38a8 m_tree2B8;                    // +0x2b8
    CVtable_012b38f0 m_tree2E8;                    // +0x2e8
    PKCFrallocStatic<CSoundEventGroup>  m_eventGroups;                      // +0x318
    long             m_330;                        // +0x330
    PKCHandleBasedMemoryPool Pool;        // +0x334
    CSoundEventSet(long eventCount, long playbackCount, long poolSize);
    ~CSoundEventSet();
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_ADDPLAYBACK_ONE
    void AddPlayback(CCodaPlayback* playback);      // opt-in (row 0x00C21E90): onto the list at +0x228. Declaration only.
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_PLAYBACK_CALLS
    void RemovePlayback(CCodaPlayback* playback);   // 0x00C21EA0, off the list at +0x228
#endif
};


FABLE_STATIC_ASSERT_AT(237, offsetof(CSoundEventSet,List)==0);
FABLE_STATIC_ASSERT_AT(238, offsetof(CSoundEventSet,m_events)==0x30);
FABLE_STATIC_ASSERT_AT(239, offsetof(CSoundEventSet,m_playbacks)==0x1f8);
FABLE_STATIC_ASSERT_AT(240, offsetof(CSoundEventSet,m_eventGroups)==0x318);
FABLE_STATIC_ASSERT_AT(241, offsetof(CSoundEventSet,Pool)==0x334);
FABLE_STATIC_ASSERT_AT(242, sizeof(CSoundEventSet)==0x788);
#else
struct CVtable_012b3ec8:public PKCTRList<CPooledResource> {   // 0x30 bytes, vtable 0x012B3EC8
#ifdef FABLE_RETAIL_SOUND_LIST_CONSTRUCTION_PASS33
 explicit CVtable_012b3ec8(PKCContainer_00c17b70* impl) : PKCTRList<CPooledResource>(impl) {}
#endif
 virtual int IsEqual(const void*,const void*)const;            // slot 0 (0x00C24D10)
 virtual int IsLess(const void*,const void*)const;             // slot 1 (0x00C24D40)
 virtual int IsKeyEqual(const void*,const void*)const;         // slot 2 (0x00C24D60)
 virtual int IsKeyLess(const void*,const void*)const;          // slot 3 (0x00C24D80)
 unsigned char Tree[0x28];                                     // +0x08 PKCTRRedblackTree (dtor 0x00C19250; class only under the pass23 macro)
};
struct CSoundEventSet {
 CVtable_012b3ec8 List;                                        // +0x000
 unsigned char Unrecovered30[0x334-0x30];                      // parameter blocks, bank arrays, resources (0x00C22520 member teardown)
 PKCHandleBasedMemoryPool Pool;                                // +0x334 (manager +0x360)
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_TABLE
 CSoundEventSet(long,long,long);                               // 0x00C222D0: events, playbacks, pool size
#else
 CSoundEventSet(float,float,float);                            // 0x00C222D0
#endif
 ~CSoundEventSet();                                            // 0x00C22520 (not virtual)
};
FABLE_STATIC_ASSERT_AT(55, sizeof(CVtable_012b3ec8)==0x30);
FABLE_STATIC_ASSERT_AT(56, offsetof(CSoundEventSet,List)==0);
FABLE_STATIC_ASSERT_AT(57, offsetof(CSoundEventSet,Pool)==0x334);
FABLE_STATIC_ASSERT_AT(58, sizeof(CSoundEventSet)==0x784);
#endif
#else
struct CSoundEventSet:public PKCTRList<CPooledResource> {
 CSoundEventSet();
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
#ifdef FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
 unsigned char Unrecovered08[0xd8-8];
 CSoundEventGroupList ActiveGroups;
 unsigned char UnrecoveredE0[0x318-0xe0];
 PKCFrallocStatic<CSoundEventGroup> Groups;
 unsigned long Unrecovered330;
 CSoundEventGroup* AllocateGroup();
#ifdef FABLE_RETAIL_PK_FRALLOC_FREE
 void ReturnGroup(CSoundEventGroup* group);                         // 0x00C222B0
#endif
#else
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
 // NF63 (round 7, row 0x00C120A0): the fixed event pool at set+0x30 (manager+0x5C; count +0x60, accessor
 // PKCFrallocStatic<CSoundEvent>::Get 0x00C13620, 0xB4-byte events), as the landed CSoundEventManager rows 0x00C123B0 / 0x00C125E0 /
 // 0x00C12680 / 0x00C12720 read it. Same 0x1C0 bytes as Unrecovered08.
 unsigned char Unrecovered08[0x28];
 PKCFrallocStatic<CSoundEvent> Events;
#ifdef FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
 // The full event pool includes the ring pointer at +14.
 unsigned char Unrecovered48[0x1c0-0x28-0x18];
 CSoundEvent* TakeFreeEvent();
 CSoundEvent* FindItem(unsigned long priority);
#else
 unsigned char Unrecovered44[0x1c0-0x28-0x14];
#endif
#else
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
 // The three lists receive the new event through Add (slot 9).
 unsigned char Unrecovered08[0xd8-8];
 CSoundEventList m_viewD8;
#ifdef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
 unsigned char UnrecoveredE0[0x108-0xe0];
 CWaitingForDataList WaitingForData;
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
 unsigned char Unrecovered110[0x138-0x110];
 CSoundEventList WaitingForPlayer;
 unsigned char Unrecovered140[0x168-0x140];
 CSoundEventList WaitingForMemory;
 unsigned char Unrecovered170[0x198-0x170];
#else
 unsigned char Unrecovered110[0x198-0x110];
#endif
 CSoundEvent* FindWaitingForData(CSample*);
#else
 unsigned char UnrecoveredE0[0x198-0xe0];
#endif
 CSoundEventList m_view198;
 unsigned char Unrecovered1A0[0x1c8-0x1a0];
#else
 unsigned char Unrecovered08[0x1c0];
#endif
#endif
 CSoundEventList ListeningEvents;
#ifdef FABLE_RETAIL_STATE_OWNER_PASS33
 void ReturnEvent(CSoundEvent*);
#endif
#ifdef FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
 // NativeC1C50B/C1C513 count atmanager+228; poolaccessC13700+10.
 unsigned char Unrecovered1d0[0x28];
 PKCFrallocStatic<CCodaPlayback> Playbacks;
#ifdef FABLE_RETAIL_PK_FRALLOC_FREE
 void ReturnPlayback(CCodaPlayback* playback);                      // 0x00C22040
 void RemovePlayback(CCodaPlayback* playback);                      // 0x00C21EA0, from the list at +0x228
#endif
 unsigned char Unrecovered20c[0x128];
#else
#ifdef FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
 unsigned char Unrecovered1d0[0x258-0x1d0];
 CStreamBufferQueue CachedBuffers;
 CStreamBufferQueue IdleBuffers;
 CStreamBufferQueue BusyBuffers;
 CStreamBufferQueue LoadingBuffers;
 unsigned char Unrecovered318[0x330-0x318];
 long UseStamp;
#else
 unsigned char Unrecovered1d0[0x164];
#endif
#endif
#endif // FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
 PKCHandleBasedMemoryPool Pool;
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_ADDPLAYBACK_ONE
 void AddPlayback(struct CCodaPlayback*);                            // opt-in (row 0x00C271F0): 0x00C21E90. Declaration only.
#endif
 long AllocateHandle(CSoundEventManager*,long,long);
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_PLAYER_POOL
 // Opt-in, declarations only (row 0x00C10C90 CSoundEventManager::GetPhysicalPlayer): a free physical player from the pool at +0x1F8, and the busy one below a priority from the list at +0x228.
 void* GetFreeSlot();                                                // 0x00C21E50
 struct CSoundEventEntry* FindEntry(unsigned long key);              // 0x00C21EB0
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_FINDWITHFIELD
 // NF63 (round 7, rows 0x00C12460 / 0x00C12520): the keyed finds the manager's StopEventsWithField10 / StopEventsWithField24 repeat
 // until null (each builds a key visitor, vtable 0x012B3848 at 0x00C21FA0, and runs it through slot 10 ForEach); descriptive names
 // after their callers (libpk has no PDB). Declarations only.
 CPooledResource* FindWithField24(void*);                            // 0x00C21FA0
 CPooledResource* FindWithField10(void*);                            // 0x00C21FF0
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTSET_BANK_VISITORS
 // Retail opt-in (NE3, 2026-12-22): what CSoundEventManager::ReleaseBank 0x00C12140 calls when a bank goes away. Descriptive names; declarations only.
 CPooledResource* FindWithBank(class CStreamSoundBank*);             // 0x00C21F50
 void ReleaseBankBuffers(class CStreamSoundBank*);                   // 0x00C22260
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
 // C21E20 searches child list+d8 then this via each genuine key slot17.
 CSoundEvent* FindInChildThenSelf(long);
#endif
};
#endif // FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#endif
