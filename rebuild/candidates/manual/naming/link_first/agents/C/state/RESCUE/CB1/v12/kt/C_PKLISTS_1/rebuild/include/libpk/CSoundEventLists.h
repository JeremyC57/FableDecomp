#ifndef FABLE_LIBPK_CSOUNDEVENTLISTS_H
#define FABLE_LIBPK_CSOUNDEVENTLISTS_H
// The ten lists of the sound event set (constructor 0x00C222D0, destructor 0x00C22520): its pooled resources and controls, the events by priority, by
// sample and by the sample they wait for, the playbacks by priority, and the four lists of the stream buffers. Descriptive names (libpk has no PDB or
// RTTI). Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container
// (slots 0 to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_LIBPK_LIST_KEYS
#define FABLE_RETAIL_LIBPK_LIST_KEYS
#endif
#ifndef FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#endif
#ifndef FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#endif
#ifndef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#endif
#ifndef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#endif
#ifndef FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#endif
#ifndef FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#endif
#ifndef FABLE_RETAIL_PKCTRUNKEYEDLIST
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#endif
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CCodaPlayback.h"
#include "libpk/CAudioFormat.h"
#include "libpk/CStreamBuffer.h"

class CSoundControl {                                     // only the slot that the list reads is known: the comparators 0x00C24E70 to 0x00C24EE0 call slot 0
public:
    virtual const unsigned long& GetIndexSlot() const;
};

class CPooledResourceList : public PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot> {   // table 0x012B3EC8, over 0x012B3BF8
public:
    CPooledResourceList(PKCTRAllocator* allocator) : PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>(&m_tree), m_tree(allocator) { }
    virtual ~CPooledResourceList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CSoundControlList : public PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot> {   // table 0x012B3F10, over 0x012B3C40
public:
    CSoundControlList(PKCTRAllocator* allocator) : PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>(&m_tree), m_tree(allocator) { }
    virtual ~CSoundControlList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CEventPriorityList : public PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority> {   // table 0x012B3AC8, over 0x012B3CD0
public:
    CEventPriorityList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>(&m_tree), m_tree(allocator) { }
    virtual ~CEventPriorityList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CListeningEventList : public PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef> {   // table 0x012B3B10, over 0x012B3D18
public:
    CListeningEventList(PKCTRAllocator* allocator) : PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>(&m_tree), m_tree(allocator) { }
    virtual ~CListeningEventList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CEventSampleList : public PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample> {   // table 0x012B3F58, over 0x012B3C88
public:
    CEventSampleList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>(&m_tree), m_tree(allocator) { }
    virtual ~CEventSampleList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CPlaybackPriorityList : public PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority> {   // table 0x012B3B58, over 0x012B3D60
public:
    CPlaybackPriorityList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>(&m_tree), m_tree(allocator) { }
    virtual ~CPlaybackPriorityList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CIdleBufferList : public PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse> {   // table 0x012B3860, over 0x012B3DF0
public:
    CIdleBufferList(PKCTRAllocator* allocator) : PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>(&m_tree), m_tree(allocator) { }
    virtual ~CIdleBufferList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CBusyBufferList : public PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers> {   // table 0x012B38A8, over 0x012B3E38
public:
    CBusyBufferList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>(&m_tree), m_tree(allocator) { }
    virtual ~CBusyBufferList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CLoadingBufferList : public PKCTRUnkeyedList<CStreamBuffer> {   // table 0x012B38F0, over 0x012B3E80
public:
    CLoadingBufferList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CStreamBuffer>(&m_tree), m_tree(allocator) { }
    virtual ~CLoadingBufferList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CCachedBufferList : public PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample> {   // table 0x012B3BA8, over 0x012B3DA8
public:
    CCachedBufferList(PKCTRAllocator* allocator) : PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>(&m_tree), m_tree(allocator) { }
    virtual ~CCachedBufferList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CSOUNDEVENTLISTS_H
