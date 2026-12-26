#ifndef FABLE_LIBPK_CSTREAMSOUNDBANK_H
#define FABLE_LIBPK_CSTREAMSOUNDBANK_H
#include "libpk/PKCTRList.h"
#include "libpk/CStreamBlockReader.h"
#ifdef FABLE_RETAIL_BANK_CLASS            // the class itself, with the lists and the load log
#define FABLE_RETAIL_BANK_LISTS
#define FABLE_RETAIL_BANK_LOAD_LOG
#endif
#ifdef FABLE_RETAIL_BANK_LISTS
// The four lists of a sound bank (kit C_BANK_LISTS_1): members at +0x38, +0x50, +0x60 and +0x74 of the bank, built by its constructor 0x00C0EDF0 and destroyed by 0x00C0ECE0. Each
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
#ifdef FABLE_RETAIL_BANK_LOAD_LOG
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CSegmentFile.h"
#include "rebuild_abi.h"
// What the bank's load chain (0x00C17640 and the functions below it) works with: the log, the request and one line of a .lut bank's lookup table. From libpk/CScriptHost.h, which
// this header replaces (kit C_BANK_CLASS_1, 2026-12-23). Descriptive names (no PDB or RTTI for libpk).
struct CLoadMessage {
 bool Error;
 CString Text;
 unsigned long Sequence;
};
class CLoadLog:public PKCTRList<CLoadMessage> {
public:
 CLoadLog();
 virtual ~CLoadLog();
 virtual int IsEqual(const void*,const void*)const;
 virtual int IsLess(const void*,const void*)const;
 virtual int IsKeyEqual(const void*,const void*)const;
 virtual int IsKeyLess(const void*,const void*)const;
 virtual void TransferAllFrom(PKCTRList<CLoadMessage>*);
 virtual CLoadMessage* FindByKey(const unsigned long&);
 CString& AddError();
#ifdef FABLE_RETAIL_CLOADLOG_MESSAGE_PASS23
 CString& AddMessage(); // NativeC307E0 non-error message; same actual record/list family.
#endif
 bool IsOk()const;
#ifdef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
 void SetSourceName(const char*); // Native direct C308A0 binding.
#endif
 PKCTRRedblackTree Tree;
 bool Valid;
};
#ifdef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
struct CItemDispatcher;
struct SBankRequest {
 SBankRequest() : CriteriaTriggers(0), NumberTriggers(0), Chunk(0x1000) { }
 CItemDispatcher* CriteriaTriggers;CItemDispatcher* NumberTriggers;unsigned long Chunk;
 bool SampleNameTriggers,NamedTriggers,Option76,Option74,Option75,EnableBothExtra;
};
#else
struct SBankRequest { fable_u32 Unknown0,Unknown4,Chunk; };
#endif
struct SLookupEntry { fable_i32 Key,Length,Offset; };
long __fastcall ReadBankInfoCount(CSegmentFile* file);                  // 0x00C16E10
#endif
#ifdef FABLE_RETAIL_BANK_CLASS
#include "libpk/CItemList.h"
#include "libpk/CPtrArray.h"
#include "engine/LHA_CBank.h"
// The sound bank: LHA::CBank (class records of Ego_r.pdb and FableWin.pdb; its seven slots) on a bank file, table 0x012B25A8, 0xA4 bytes. The class name is the one that the event
// manager's functions have for it (CSoundEventManager::PlayEvent 0x00C12E50 receives it as LHA::CBank&); it was CScriptHost, CUnprovenPKObject_00c099f0, CVtable_012b25a8 and
// others here. The names of the slots are the interface's, the other member names are descriptive.
struct CSoundSystem;
struct CAudioFormat;
class CStreamSoundBank : public LHA::CBank {
public:
    CStreamSoundBank(CSoundSystem* system);                             // 0x00C0EDF0
    virtual void DeleteMe();                                            // slot 0: 0x00C0E970
    virtual unsigned int GetAudioDriverCount();                         // slot 1: 0x00C0E980
    virtual LHA::CDriver* GetAudioDriver(unsigned int index);           // slot 2: 0x00C0EB70
    virtual void RemoveDeferredTriggerTable();                          // slot 3: 0x00C0EA10
    virtual int GetDeferredTriggerParams(unsigned int key, unsigned int& offset, unsigned int& size);   // slot 4: 0x00C0E6B0
    virtual bool SetBinaryLocation(const unsigned short* path);         // slot 5: 0x00C0E600
    virtual ~CStreamSoundBank();                                        // slot 6: 0x00C0FFA0, destructor 0x00C0ECE0
    CSample* CreateSample(const CAudioFormat* format, unsigned long dataOffset);            // 0x00C0E700
    CSample* CreateMemorySample(const CAudioFormat& format, void* data, unsigned int containsRiffEncoding);        // 0x00C0E770
    CSample* CreateBufferedSample(const CAudioFormat* format, unsigned long position, long headerSize, long compressed);       // 0x00C0E7E0
    CDriver* CreateDriver(CSample* sample, const CSoundPlayParameters& params);             // 0x00C0E870
    CDriverGroup* CreateGroup(unsigned long number);                    // 0x00C0E8E0
    CDriverGroup* FindGroup(unsigned long number);                      // 0x00C0E950
    CDriver* GetDriver(unsigned long index);                            // 0x00C0EA70
    void DeleteDriver(CDriver* driver);                                 // 0x00C0EAD0
    void DeleteAllDrivers();                                            // 0x00C0EAF0
    void DeleteGroup(CDriverGroup* group);                              // 0x00C0EB20
    void DeleteAllGroups();                                             // 0x00C0EB40
    void DeleteSample(CSample* sample);                                 // 0x00C0EC10: with the drivers that play it
    void DeleteAllSamples();                                            // 0x00C0EC60
    void DeleteUnreferencedSamples();                                   // 0x00C0EC90
    void AddDeferredTrigger(unsigned long key, unsigned long offset, unsigned long size);   // 0x00C0E9E0
    unsigned long GetAlignment() const;                                 // 0x00C0E6E0: the block size of the bank file
    void Lock();                                                        // 0x00C0E5E0
    void Unlock();                                                      // 0x00C0E5C0
    CStreamBlockReader* m_pStream;                                      // +0x04 the open file of a .lug or .lut bank
    CSoundSystem* m_pSystem;                                            // +0x08
    CItemDispatcher m_items;                                            // +0x0C the bank's own event triggers
    CPtrArray<CSample*> m_samples;                                      // +0x2C
    CBufferedSampleList m_bufferedSamples;                              // +0x38
    long m_bDeferred;                                                   // +0x48 a .lut bank: its samples come with the trigger that asks for them
    long m_highestPriority;                                             // +0x4C
    CDriverList m_drivers;                                              // +0x50
    CDeferredTriggerList m_deferredTriggers;                            // +0x60
    long m_70;                                                          // +0x70 -1; no landed function reads it
    CDriverGroupList m_groups;                                          // +0x74
};
FABLE_STATIC_ASSERT(sizeof(CStreamSoundBank)==0xa4);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_samples)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_bDeferred)==0x48);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_drivers)==0x50);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_groups)==0x74);
#else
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
#endif // FABLE_RETAIL_BANK_CLASS
#endif
