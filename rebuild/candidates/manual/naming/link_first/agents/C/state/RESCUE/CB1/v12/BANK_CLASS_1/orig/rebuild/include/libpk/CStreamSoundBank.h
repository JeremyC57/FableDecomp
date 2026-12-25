#ifndef FABLE_LIBPK_CSTREAMSOUNDBANK_H
#define FABLE_LIBPK_CSTREAMSOUNDBANK_H
#include "libpk/PKCTRList.h"
#include "libpk/CStreamBlockReader.h"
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
// Descriptive keyed lookup, native FindByKey slot17,20-byte native prefix.
class CStreamBankLookup:public PKCTRList<void> {
public:
 CStreamBankLookup();
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
 virtual void TransferAllFrom(CStreamBankLookup*);
 virtual void* FindByKey(const void*);
 unsigned char Unrecovered08[12];
};
// Native accessed prefix: block-reader4, sample lookup38,allocation key4c,driver lookup50.
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
// P50STREAM opt-in (row 0x00C12E50): the streamed bank is the object LHA::CEngine::PlayEvent receives as LHA::CBank&; the
// row reads it at offset 0 with no adjustment, so the interface is its first base and the +0 word is that base's vfptr.
#include "engine/LHA_CBank.h"
class CStreamSoundBank : public LHA::CBank {
public:
 // The concrete bank implements the interface (declarations only; nothing here defines or calls them).
 virtual void DeleteMe();
 virtual unsigned int GetAudioDriverCount();
 virtual LHA::CDriver* GetAudioDriver(unsigned int index);
 virtual void RemoveDeferredTriggerTable();
 virtual int GetDeferredTriggerParams(unsigned int key, unsigned int& offset, unsigned int& size);
 virtual bool SetBinaryLocation(const unsigned short* path);
 virtual ~CStreamSoundBank();
#else
class CStreamSoundBank {
public:
 unsigned char Unrecovered00[4];
#endif
 CStreamBlockReader* m_pStream;
#ifdef FABLE_RETAIL_CSTREAMSOUNDBANK_SAMPLE_ARRAY
 // Retail opt-in (NE3, 2026-12-22): the bank's sample pointer array (0x00C0ECE0 / 0x00C0EDF0 build it at +0x2C), walked by CSoundEventManager::ReleaseBank 0x00C12140.
 unsigned char Unrecovered08[0x24];
 struct CSample** Samples;                                            // +0x2c
 long SampleCapacity;                                                 // +0x30
 unsigned long SampleCount;                                           // +0x34
#else
 unsigned char Unrecovered08[0x30];
#endif
 CStreamBankLookup m_samples;
 long m_padding;
 CStreamBankLookup m_drivers;
};
#endif
