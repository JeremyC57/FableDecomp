"""headers.py ROOT : (after NE3_ITEM_LISTS_1) the header edits of NE3_BANK_LISTS_1"""
import sys
R=sys.argv[1]+'/rebuild/include/'
def rd(p): return open(R+p,newline='').read()
def wr(p,t): open(R+p,'w',newline='').write(t)
def one(t,x,y): assert t.count(x)==1,(t.count(x),x[:80]); return t.replace(x,y)
t=rd('libpk/PKCTRKeyedList.h'); assert '\r' not in t
t=t.rstrip('\n')+'''

#if defined(FABLE_RETAIL_PKCTRMULTIKEYEDLIST) && !defined(FABLE_LIBPK_PKCTRMULTIKEYEDLIST)     // a guard of its own: another header may have included this one without the opt-in
#define FABLE_LIBPK_PKCTRMULTIKEYEDLIST
// PKCTRMultiKeyedList<T, V, Getter> -- the keyed list that takes several items with one key: two items are the same only when they are one object (IsEqual compares the addresses) and
// items with one key are ordered by address (IsLess); the other four functions are those of PKCTRKeyedList. Descriptive, like PKCTRKeyedList: libpk has no PDB or RTTI. Read in retail for
// the drivers of a sound bank, keyed by their sample: tables 0x012B2488 (this class) and 0x012B2350 (CDriverList), comparators 0x00C0F660, 0x00C0F680, 0x00C0F6A0 and 0x00C0F6C0.
template <class T, class V, const V& (T::*Getter)() const>
class PKCTRMultiKeyedList : public PKCTRList<T> {
public:
    explicit PKCTRMultiKeyedList(PKCContainer_00c17b70* impl) : PKCTRList<T>(impl) { }
    virtual ~PKCTRMultiKeyedList() { }
    virtual int IsEqual(const void* a, const void* b) const;            // slot 0
    virtual int IsLess(const void* a, const void* b) const;             // slot 1
    virtual int IsKeyEqual(const void* key, const void* item) const;    // slot 2
    virtual int IsKeyLess(const void* key, const void* item) const;     // slot 3
    virtual void TransferAllFrom(PKCTRList<T>* source);                 // slot 16
    virtual T* FindByKey(const V& key);                                 // slot 17: the first item found with the key
};
#endif
'''; wr('libpk/PKCTRKeyedList.h',t)
t=rd('libpk/CCustomDriver.h'); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
t=one(t,'''    CSample* m_pSample;
    CSoundPlayParameters Params;
''','''#ifdef FABLE_RETAIL_BANK_LISTS
    CSample* const& GetSample() const { return m_pSample; }            // the key of CDriverList (libpk/CStreamSoundBank.h)
#endif
    CSample* m_pSample;
    CSoundPlayParameters Params;
'''); wr('libpk/CCustomDriver.h',t.replace('\n',nl))
t=rd('libpk/CDriverGroup.h'); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
t=one(t,'    void RemoveAllDrivers();\n','''    void RemoveAllDrivers();
#ifdef FABLE_RETAIL_BANK_LISTS
    const unsigned long& GetNumber() const { return m_number; }        // the key of CDriverGroupList (libpk/CStreamSoundBank.h)
#endif
'''); wr('libpk/CDriverGroup.h',t.replace('\n',nl))
t=rd('libpk/CStreamSoundBank.h'); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
t=one(t,'#include "libpk/CStreamBlockReader.h"\n','''#include "libpk/CStreamBlockReader.h"
#ifdef FABLE_RETAIL_BANK_LISTS
// The four lists of a sound bank (kit NE3_BANK_LISTS_1): members at +0x38, +0x50, +0x60 and +0x74 of the bank, built by its constructor 0x00C0EDF0 and destroyed by 0x00C0ECE0. Each
// owns its container and adds nothing else to the keyed list below it. Descriptive names (no PDB or RTTI for libpk); the item classes and three of the list names are landed ones.
// The keyed classes' tables are 0x012B2440, 0x012B2488, 0x012B24D0 and 0x012B2518 in the same order.
#ifndef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23       // the opt-in of libpk/PKCTRMorphable.h
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23 // the opt-in of libpk/PKCTRRedblackTree.h
#endif
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31 // the opt-in of libpk/CSoundPlayParameters.h
#endif
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRMorphable.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CDriverGroup.h"
struct CBufferedSample {                                                // a sample that is read from the bank file; only the key is known here
    const unsigned long& GetPosition() const { return m_position; }
    unsigned char _pad00[0x28];
    unsigned long m_position;                                           // +0x28 where it starts in the file: CSoundEventManager::PlayEvent 0x00C12E50 looks it up by the position it is given
};
struct CDeferredTrigger {                                               // 12 bytes, made by the bank's member 0x00C0E9E0 from a key, an offset and a length of the bank's lookup table
    const unsigned long& GetKey() const { return m_key; }
    unsigned long m_key;                                                // +0x00
    unsigned long m_offset;                                             // +0x04
    unsigned long m_size;                                               // +0x08: LHA::CBank (Ego_r and FableWin type records) has GetDeferredTriggerParams(uint, uint& offset, uint& size), slot 4, here 0x00C0E6B0
};
class CBufferedSampleList : public PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition> {      // table 0x012B2560, 0x10 bytes
public:
    CBufferedSampleList(long mode) : PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>(&m_container), m_container(mode) { }     // 0x00C0FDF0
    virtual ~CBufferedSampleList() { }                                  // 0x00C0FE40
    PKCTRMorphable m_container;                                         // +0x08
};
class CDriverList : public PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample> {                                // table 0x012B2350, 0x10 bytes
public:
    CDriverList(long mode) : PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>(&m_container), m_container(mode) { }                               // 0x00C0FE90
    virtual ~CDriverList() { }                                          // 0x00C0F580
    PKCTRMorphable m_container;                                         // +0x08
};
class CDeferredTriggerList : public PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey> {                   // table 0x012B23A0, 0x10 bytes
public:
    CDeferredTriggerList(long mode) : PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>(&m_container), m_container(mode) { }                  // 0x00C0FEE0
    virtual ~CDeferredTriggerList() { }                                     // 0x00C0F780
    PKCTRMorphable m_container;                                         // +0x08
};
class CDriverGroupList : public PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber> {                 // table 0x012B23F0, 0x30 bytes
public:
    CDriverGroupList(PKCTRAllocator* allocator) : PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber>(&m_container), m_container(allocator) { }   // 0x00C0FF30
    virtual ~CDriverGroupList() { }                                     // 0x00C0F980
    PKCTRRedblackTree m_container;                                      // +0x08: always a tree
};
#endif
'''); wr('libpk/CStreamSoundBank.h',t.replace('\n',nl))
