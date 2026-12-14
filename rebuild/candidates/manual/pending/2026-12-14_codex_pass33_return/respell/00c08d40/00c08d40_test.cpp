#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include <string.h>
#define FABLE_RETAIL_SOUND_BANK_API_PASS33
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/CSoundSystem.h"
#include "libpk/CScriptHost.h"
#include "libpk/PKCFileManager.h"

static bool observe;
static unsigned stage;
static unsigned destroyed;
inline CLockPair_00c10100::CLockPair_00c10100() {}
inline CLockPair_00c10100::~CLockPair_00c10100() {}
inline CSoundSystem::CSoundSystem(CSoundSystemSetup*, CSteeringWorldEntry*) {}
inline CSoundSystem::~CSoundSystem() { ++destroyed; }
inline PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { assert(allocator==0); }
inline PKCTRRedblackTree::~PKCTRRedblackTree() { if (observe) assert(stage++==5); }
inline PKCContainer_00c17b70::~PKCContainer_00c17b70() {}
inline void CVtable_012b1c98::TransferAllFrom(CSoundList*) { abort(); }
inline int PKCTRRedblackTree::IsArray() { abort(); return 0; }
inline int PKCTRRedblackTree::IsTree() { abort(); return 0; }
inline void PKCTRRedblackTree::MorphToArray(void*) { abort(); }
inline void PKCTRRedblackTree::MorphToTree(void*) { abort(); }
inline void PKCTRRedblackTree::Reserve(long) { abort(); }
inline void PKCTRRedblackTree::Add(void*,void*) { abort(); }
inline void PKCTRRedblackTree::Remove(void*,void*) { abort(); }
inline void* PKCTRRedblackTree::Find(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCTRRedblackTree::GetItemByIndex(long) { abort(); return 0; }
inline long PKCTRRedblackTree::GetCount() { abort(); return 0; }
inline void* PKCTRRedblackTree::GetFirst() { abort(); return 0; }
inline void* PKCTRRedblackTree::GetLast() { abort(); return 0; }
inline void PKCTRRedblackTree::ForEach(void*) { abort(); }
inline int PKCContainer_00c17b70::IsArray() { abort(); return 0; }
inline int PKCContainer_00c17b70::IsTree() { abort(); return 0; }
inline void PKCContainer_00c17b70::MorphToArray(void*) { abort(); }
inline void PKCContainer_00c17b70::MorphToTree(void*) { abort(); }
inline void PKCContainer_00c17b70::Reserve(long) { abort(); }
inline void PKCContainer_00c17b70::Add(void*,void*) { abort(); }
inline void PKCContainer_00c17b70::Remove(void*,void*) { abort(); }
inline void* PKCContainer_00c17b70::Find(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::FindByKey(void*,const void*) { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetItemByIndex(long) { abort(); return 0; }
inline long PKCContainer_00c17b70::GetCount() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetFirst() { abort(); return 0; }
inline void* PKCContainer_00c17b70::GetLast() { abort(); return 0; }
inline void PKCContainer_00c17b70::ForEach(void*) { abort(); }
inline int CVtable_012b1c98::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b1c98::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b1c98::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b1c98::IsKeyLess(const void*,const void*) const { abort(); return 0; }
template<class T> inline void PKCTRList<T>::MorphToArray() { abort(); }
template<class T> inline void PKCTRList<T>::MorphToTree() { abort(); }
template<class T> inline T* PKCTRList<T>::Find(const T*) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Remove(T*) { abort(); }
template<class T> inline void PKCTRList<T>::Add(T*) { abort(); }
template<class T> inline void PKCTRList<T>::ForEach(void*) { abort(); }
template<class T> inline T* PKCTRList<T>::GetFirst() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetLast() { abort(); return 0; }
template<class T> inline T* PKCTRList<T>::GetItemByIndex(long) { abort(); return 0; }
template<class T> inline void PKCTRList<T>::Reserve(long) { abort(); }
template<class T> inline long PKCTRList<T>::GetCount() { abort(); return 0; }

template<class T> static void require(T p) { assert(p!=0); }
static unsigned entered, made;
static CSoundSystem* current;
PKCCriticalSection g_lock_0143bb14;
inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* guard)
{
    assert(guard==&g_lock_0143bb14 && !entered);
    entered=1;
}
inline PKCProtectionInstance::~PKCProtectionInstance() { assert(entered==1); entered=0; }
#ifndef FABLE_TEST_WITH_COMPLETE_INTERFACE
inline void CSoundSystem::Process() { abort(); }
inline bool CSoundSystem::ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&) { abort(); return 0; }
inline void CSoundSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&) { abort(); }
inline LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { abort(); return 0; }
inline void CSoundSystem::EnableMusicSystem(const LHA::CInitialiseMusicOptions&) { abort(); }
inline LHA::CMusicSystem* CSoundSystem::GetMusicSystem() { abort(); return 0; }
inline LHA::CEngine* CSoundSystem::GetEngine() { abort(); return 0; }
inline LHA::CMixer* CSoundSystem::GetMixer() { abort(); return 0; }
inline LHA::CEventTriggers* CSoundSystem::GetEventTriggers() { abort(); return 0; }
inline LHA::CCustomDrivers* CSoundSystem::GetCustomDrivers() { abort(); return 0; }
inline void CSoundSystem::SetBankParsingBufferSize(unsigned int) { abort(); }
inline LHA::CDebugSystem* CSoundSystem::GetDebugSystem() { abort(); return 0; }
inline void CSoundSystem::DeleteMe() { abort(); }

#else

inline void CSoundSystem::Update() { assert(entered && this==current); ++made; }

struct Writer : LHA::CBinaryDataWriter {
    virtual bool Write(void*,unsigned int) { abort(); return false; }
};
static Writer output;
static unsigned short fileName[3];
static bool result;
inline CVtable_012b1b40::CVtable_012b1b40(void* p) : Writer(static_cast<LHA::CBinaryDataWriter*>(p))
{
    if (current) { assert(entered && p==&output); ++made; }
}
inline void CVtable_012b1b40::Invoke() { abort(); }
inline bool FABLE_FASTCALL Process_00c172f0(CProcessor_00c09110* loader, void* name, void* capacity, CRequest_00c09110* request)
{
    assert(entered && loader==current->Loader && name==fileName && (unsigned)capacity==current->Capacity);
    assert(static_cast<CVtable_012b1b40*>(request)->Writer==&output && made==1);
    ++made;
    return result;
}

static PKCDeferredBank::MapOwner mapOwner;
static LHA::CInitialiseAtmosOptions atmos;
inline PKCDeferredBank::PKCDeferredBank(CSoundSystem* p,const LHA::CInitialiseAtmosOptions& options,int n)
    : Owner(&mapOwner)
{
    if (p) {
        assert(entered && p==current && n==p->LimitA && &options==&atmos && options.GameMap);
        mapOwner.GameMap=options.GameMap;
        ++made;
    }
}

static LHA::CInitialiseMusicOptions music;
inline CSoundPlayer::CSoundPlayer(CSoundSystem* p,const LHA::CInitialiseMusicOptions& options,long rate)
{
    if (p) {
        assert(entered && p==current && &options==&music && rate==44100);
        ++made;
    }
}
inline CSoundPlayer::~CSoundPlayer() {}
#endif
static LHA::CLoadBankOptions params;
static unsigned short path[64];
static CScriptHost* live;
static unsigned alignment, depth, unlocks, opens, calls, bankDepth, releases, strings;
static CLockPair_00c10100* locked[2];
static bool success;
static void* file;
static char empty[1];
char* _afxPchNil=empty;
static bool failAllocation;
static unsigned breaks;
static void FABLE_FASTCALL onError(const char*) { ++breaks; }
PFNASSERTHOOK g_pfnAssertHook=onError;
void* operator new(size_t bytes)
{
    if (failAllocation && bytes==sizeof(CScriptHost)) {
        failAllocation=false;
        return 0;
    }
    return malloc(bytes);
}
void operator delete(void* p) { free(p); }
inline CDebugBreak::CDebugBreak() { throw 54; }
inline CString& FABLE_FASTCALL CString::operator<<(const char*) { return *this; }
inline CString& FABLE_FASTCALL CString::operator<<(long) { return *this; }
inline CString::~CString() {}
inline CString::CString(const CString& s) : m_pchData(s.m_pchData) {}
inline const CString& CString::operator=(const char* s) { m_pchData=const_cast<char*>(s); return *this; }
inline CString CString::Right(int n) const
{
    CString part;
    size_t len=strlen(m_pchData);
    part.m_pchData=m_pchData+(len>(size_t)n ? len-n : 0);
    return part;
}
inline int CString::CompareNoCase(const char* suffix) const { return _stricmp(m_pchData,suffix); }
inline void FABLE_FASTCALL WideToMultiByte(const unsigned short* wide,char* narrow,int cap)
{
    assert(entered && wide==path && cap==256 && depth==unlocks && !bankDepth);
    ++strings;
    do { *narrow++=char(*wide); } while (*wide++);
}
inline CProcessor_00c09110::~CProcessor_00c09110() {}
inline void* CProcessor_00c09110::Open(const unsigned short* name)
{
    assert(entered && name==path && this==current->Loader);
    ++opens;
    return file;
}
inline CScriptHost::CScriptHost(void* owner) : Payload(0),Owner(owner)
{
    if (owner) { assert(entered && owner==current && !live); live=this; ++made; }
}
inline CScriptHost::~CScriptHost()
{
    if (Owner) { assert(this==live && !bankDepth && depth==unlocks); live=0; ++releases; }
}
inline void CScriptHost::Post() { abort(); }
inline long CScriptHost::GetEventCount() { abort(); return 0; }
inline void* CScriptHost::GetEventByIndex(unsigned long) { abort(); return 0; }
inline void CScriptHost::ClearEvents() { abort(); }
inline long CScriptHost::GetQueuedEvent(long,long*,long*) { abort(); return 0; }
inline bool CScriptHost::TryActivate(void*) { abort(); return false; }
inline unsigned long CScriptHost::GetAlignment() const { assert(entered && this==live); return alignment; }
inline void CScriptHost::Lock() { assert(entered && !bankDepth && this==live); ++bankDepth; }
inline void CScriptHost::Unlock() { assert(bankDepth==1 && !unlocks && this==live); --bankDepth; }
inline void CLockPair_00c10100::Lock() { assert(entered && depth<2 && !bankDepth); locked[depth++]=this; }
inline void CLockPair_00c10100::Unlock() { assert(!bankDepth && unlocks<depth && locked[unlocks++]==this); }
static CLockPair_00c10100* selectScope(unsigned code)
{
    if (code==1) return &current->Locks;
    if (code==2) return &live->Locks;
    return 0;
}
inline bool FABLE_FASTCALL OpenBankFile(PKCFileManager* loader,const unsigned short* name,CScriptHost* bank,const SBankRequest* desc)
{
    assert(entered && loader==(void*)current->Loader && bank==live && name==path && bankDepth==1);
    assert(desc->NumberTriggers==selectScope(params.NumericEventTriggerScope));
    assert(desc->CriteriaTriggers==selectScope(params.TextEventTriggerScope));
    unsigned i=0;
    if (desc->CriteriaTriggers) assert(locked[i++]==desc->CriteriaTriggers);
    if (desc->NumberTriggers) assert(locked[i++]==desc->NumberTriggers);
    assert(depth==i && !unlocks);
    assert(desc->Chunk%alignment==0 && desc->Chunk>=current->Capacity && desc->Chunk-current->Capacity<alignment);
    assert(desc->SampleNameTriggers==params.GenerateEventTriggersFromWavNames);
    assert(desc->NamedTriggers==params.StoreFullText && desc->Option76==params.AllowSubEventDecoding);
    assert(desc->Option74==params.ProcessGainSendFaderFlags && desc->Option75==params.ProcessPitchSendFaderFlags);
    assert(desc->EnableBothExtra==params.ProcessEnvironmentFlags);
    ++calls;
    return success;
}

int main()
{
    { PKCProtectionInstance guard(&g_lock_0143bb14); }
    require(&WideToMultiByte);
    require(&OpenBankFile);
    require(&CLockPair_00c10100::Lock);
    require(&CLockPair_00c10100::Unlock);
    require(&CScriptHost::Lock);
    require(&CScriptHost::Unlock);
    require(&CScriptHost::GetAlignment);
    require(&CString::Right);
    require(&CString::CompareNoCase);
    CString s; s=""; s << "" << 0L;
    CScriptHost dummy(0);
#ifdef FABLE_TEST_WITH_COMPLETE_INTERFACE
    require(&CSoundSystem::Update);
    require(&Process_00c172f0);
    CVtable_012b1b40 request(&output);
    PKCDeferredBank ab(0,atmos,0);
    CSoundPlayer mb(0,music,0);
#endif
    CProcessor_00c09110 loader;
    const char* names[]={"music.lUg","step.LUT","a","amb.luk","long.lug.ext"};
    try { CDebugBreak stop; assert(false); } catch (int line) { assert(line==54); }
    for (unsigned i=0;i<4096;++i) {
        CSoundSystem owner(0,0);
        current=&owner;
        LHA::CSystem* api=&owner;
        made=0;
#ifdef FABLE_TEST_WITH_COMPLETE_INTERFACE
        {
            owner.LimitB=i%3 ? (int)(i*452777u) : 0;
            api->Process();
            assert(made==(owner.LimitB==0));
        }
        assert(!entered);
        made=0;
        {
            result=(i%3==1);
            fileName[0]=(unsigned short)(i+1);
            owner.Loader=reinterpret_cast<CProcessor_00c09110*>(&owner);
            owner.Capacity=i*1664525u+1013904223u;
            assert(api->ExtractMetaData(fileName,output)==result && made==2);
        }
        assert(!entered);
        made=0;
        {
            owner.Atmos=0;
            owner.LimitA=(int)i-2048;
            atmos.GameMap=0;
            api->EnableAtmosSystem(atmos);
            assert(!owner.Atmos && !made && !entered);
            atmos.GameMap=reinterpret_cast<LHA::CGameMap*>(&atmos);
            api->EnableAtmosSystem(atmos);
            LHA::CAtmosSystem* created=owner.Atmos;
            assert(created && made==1 && !entered);
            atmos.GameMap=(i&1) ? reinterpret_cast<LHA::CGameMap*>(&owner) : 0;
            api->EnableAtmosSystem(atmos);
            assert(made==1 && owner.Atmos==created && mapOwner.GameMap==atmos.GameMap);
            delete reinterpret_cast<PKCDeferredBank*>(created);
        }
        assert(!entered);
        made=0;
        {
            owner.Player=0;
            music.OutputPCMBufferCount=i;
            api->EnableMusicSystem(music);
            CSoundPlayer* created=owner.Player;
            assert(created && made==1 && !entered);
            ++music.OutputPCMBufferCount;
            api->EnableMusicSystem(music);
            assert(created==owner.Player && made==1);
            delete created;
        }
        assert(!entered);
        made=0;
        owner.Player=0;
        owner.Atmos=0;
        owner.DebugSystem=0;
        owner.EventManager=0;
        owner.Triggers=0;
        owner.CustomDrivers=0;
        owner.Params=0;
        api->SetBankParsingBufferSize(i+2);
        assert(owner.Capacity==i+2 && !api->GetMusicSystem() && !api->GetAtmosSystem());
        assert(!api->GetCustomDrivers() && !api->GetEngine() && !api->GetMixer());
        assert(!api->GetEventTriggers() && !api->GetDebugSystem());
        unsigned count=destroyed;
        LHA::CSystem* temp=new CSoundSystem(0,0);
        temp->DeleteMe();
        assert(destroyed==count+1);
#endif
        owner.Capacity=(i*7919u)%0x100000u;
        owner.Loader=&loader;
        alignment=1u<<(i%13);
        params.TextEventTriggerScope=i%4;
        params.NumericEventTriggerScope=(i/4)%4;
        params.GenerateEventTriggersFromWavNames=(i&16)!=0;
        params.StoreFullText=(i&32)!=0;
        params.AllowSubEventDecoding=(i&64)!=0;
        params.Preload2LocalCache=(i&128)!=0;
        params.ProcessGainSendFaderFlags=(i&256)!=0;
        params.ProcessPitchSendFaderFlags=(i&512)!=0;
        params.ProcessEnvironmentFlags=(i&1024)!=0;
        success=i%7!=0;
        file=i%3 ? &loader : 0;
        const char* text=names[i%5];
        for (unsigned k=0;k<=strlen(text);++k) path[k]=(unsigned short)text[k];
        depth=unlocks=opens=releases=calls=strings=0;
        if (!i) {
            failAllocation=true;
            try { api->LoadBank(path,params); assert(false); }
            catch (int line) { assert(line==54 && breaks==1 && !entered && !live && !made); }
        }
        CScriptHost* result=reinterpret_cast<CScriptHost*>(api->LoadBank(path,params));
        bool open=success && i%5<2;
        bool expected=success && (!open || file!=0);
        assert(calls==1 && made==1 && strings==unsigned(success) && opens==unsigned(open) && depth==unlocks && !bankDepth);
        assert((result!=0)==expected && live==result && releases==unsigned(!expected));
        if (result) {
            assert(result->Payload==(open ? file : 0));
            delete result;
        }
        assert(!live && releases==1);
        assert(!entered);
    }
    puts("00c08d40_TEST PASS 4096");
    return 0;
}
