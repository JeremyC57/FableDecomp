#ifndef FABLE_LIBPK_CSCRIPTHOST_H
#define FABLE_LIBPK_CSCRIPTHOST_H
#ifdef FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CSegmentFile.h"
#include "rebuild_abi.h"
// Descriptive names: no original libpk PDB/RTTI. Native C16F00 reads
// serialized32-bit lookup records, source+8 and bank flags+48/priority+4c.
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
class CNamedSet;
struct SBankRequest {
#ifdef FABLE_RETAIL_SOUND_BANK_API_PASS33
 SBankRequest() : CriteriaTriggers(0), NumberTriggers(0), Chunk(4096) {}
 CLockPair_00c10100* CriteriaTriggers;
 CLockPair_00c10100* NumberTriggers;
 unsigned long Chunk;
#else
 CNamedSet* CriteriaTriggers;void* NumberTriggers;unsigned long Chunk;
#endif
 bool SampleNameTriggers,NamedTriggers,Option76,Option74,Option75,EnableBothExtra;
};
#else
struct SBankRequest { fable_u32 Unknown0,Unknown4,Chunk; };
#endif
struct SLookupEntry { fable_i32 Key,Length,Offset; };
#ifdef FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
// NE3 opt-in (kit NE3_SOUND_PARAMS_1): the bank's driver groups, class table 012B23F0 at host +0x74. A view for the calls through its slots: 8 Remove,
// 9 Add, 11 GetFirst, 17 FindByKey (takes the address of the group's number, 00C0E950). GEN5's keyed-list kits bring the shared class.
struct CDriverGroup;
class CDriverGroupList : public PKCTRList<CDriverGroup> {
public:
 CDriverGroupList();
 virtual ~CDriverGroupList();
 virtual int IsEqual(const void*,const void*) const;
 virtual int IsLess(const void*,const void*) const;
 virtual int IsKeyEqual(const void*,const void*) const;
 virtual int IsKeyLess(const void*,const void*) const;
 virtual void TransferAllFrom(PKCTRList<CDriverGroup>*);
 virtual CDriverGroup* FindByKey(const unsigned long&);
 unsigned char Unrecovered08[8];
};
#endif
// Existing descriptive CScriptHost spelling is retained consistently. Native
// type012b25a8 is an audio host/bank with seven slots; owned component interiors
// outside this function's used fields remain opaque. No invented inheritance.
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CCustomDriver.h"
// Descriptive: 012B2350 and the typed list at host +0x50.
// The key passed to slot 17 is the address of a sample pointer.
class CDriverList : public PKCTRList<CDriver> {
public:
 CDriverList();
 virtual ~CDriverList();
 virtual int IsEqual(const void*,const void*) const;
 virtual int IsLess(const void*,const void*) const;
 virtual int IsKeyEqual(const void*,const void*) const;
 virtual int IsKeyLess(const void*,const void*) const;
 virtual void TransferAllFrom(PKCTRList<CDriver>*);
 virtual CDriver* FindByKey(CSample* const&);
 unsigned char Unrecovered08[8];
};
#endif
class CScriptHost {
public:
 CScriptHost(void* owner);
 virtual void Post();
 virtual long GetEventCount();
 virtual void* GetEventByIndex(unsigned long);
 virtual void ClearEvents();
 virtual long GetQueuedEvent(long,long*,long*);
 virtual bool TryActivate(void*);
 virtual ~CScriptHost();
 void* Payload;
 void* Owner;
#ifdef FABLE_RETAIL_SOUND_BANK_API_PASS33
 CLockPair_00c10100 Locks;
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
 CSample** Samples;
 unsigned long SampleCapacity,SampleCount;
 unsigned char Unrecovered38[0x10];
#else
 unsigned char Unrecovered2c[0x1c];
#endif
 unsigned long GetAlignment() const;
 void Lock();
 void Unlock();
#else
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
 unsigned char Unrecovered0c[0x20];
#ifdef FABLE_RETAIL_MEMORY_SAMPLE_PASS33
 CPtrArray<CSample*> Samples;
#else
 CSample** Samples;
 unsigned long SampleCapacity,SampleCount;
#endif
 unsigned char Unrecovered38[0x10];
#else
 unsigned char Unrecovered0c[0x3c];
#endif
#endif
 long Deferred,HighestPriority;
#ifdef FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
 CDriverList Drivers;
#ifdef FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
 unsigned char Unrecovered60[0x14];
 CDriverGroupList Groups;                       // +74
 unsigned char Unrecovered84[0x20];
#else
 unsigned char Unrecovered60[0x44];
#endif
 void DeleteAllScripts();
 void ClearAll();
 void PurgeUnreferencedOwners();
#else
#ifdef FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
 unsigned char Unrecovered50[0x24];
 CDriverGroupList Groups;                       // +74
 unsigned char Unrecovered84[0x20];
#else
 unsigned char Unrecovered50[0x54];
#endif
#endif
#ifdef FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
 struct CSample* CreateMemorySample(const struct CAudioFormat&, void*, unsigned int);
#ifdef FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
 // C32X and the 00C0E870 owner both spell the packed parameter record as a struct.
 struct CDriver* CreateDriver(struct CSample*, const struct CSoundPlayParameters&);
#else
 struct CDriver* CreateDriver(struct CSample*, const class CSoundPlayParameters&);
#endif
 void DeleteDriver(struct CDriver*);
 void DestroyOwner(struct CSample*);
#endif
#ifdef FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
 CDriverGroup* CreateGroup(unsigned long number);   // 00C0E8E0
 void DeleteGroup(CDriverGroup* group);             // 00C0EB20
 void DeleteAllGroups();                            // 00C0EB40
 CDriverGroup* FindGroup(unsigned long number);     // 00C0E950
#endif
 void QueueEvent(long key,long offset,long length);
#ifdef FABLE_RETAIL_CSCRIPTHOST_CREATESAMPLE
 // NF65 overlay opt-in (row 0x00C2E190 CBankProcessor::AddSample): the landed self row's spelling
 // ?CreateSample@CScriptHost@@QAEPAUCSample@@PBUCAudioFormat@@K@Z (0x00C0E700: `new` of a 0x24-byte sample from the format and the data
 // offset; descriptive, libpk has no PDB). The includer defines CAudioFormat. Declaration only.
 struct CSample* CreateSample(const struct CAudioFormat* format, unsigned long dataOffset);   // 0x00C0E700
#endif
};
long __fastcall ReadBankInfoCount(CSegmentFile* file);
// ECX is not consumed by native C16F00. The conventional source has an
// unused first fastcall argument; this does not assert an original source API.
#ifndef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
void __fastcall ReadDeferredBank(void*,void*,CLoadLog*,CScriptHost*,const SBankRequest*);
#endif
FABLE_STATIC_ASSERT_AT(55, sizeof(CLoadMessage)==12);
FABLE_STATIC_ASSERT_AT(56, sizeof(CLoadLog)==52);
FABLE_STATIC_ASSERT_AT(57, offsetof(CLoadLog,Valid)==0x30);
FABLE_STATIC_ASSERT_AT(58, sizeof(CScriptHost)==0xa4);
FABLE_STATIC_ASSERT_AT(59, sizeof(SLookupEntry)==12);
FABLE_STATIC_ASSERT_AT(60, offsetof(SBankRequest,Chunk)==8);
FABLE_STATIC_ASSERT_AT(61, offsetof(CScriptHost,Deferred)==0x48);
FABLE_STATIC_ASSERT_AT(62, offsetof(CScriptHost,HighestPriority)==0x4c);
#endif
#endif
