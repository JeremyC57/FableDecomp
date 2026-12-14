#pragma comment(lib,"kernel32.lib")
#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include <string.h>
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_SOUND_LIST_CONSTRUCTION_PASS33
#include "libpk/CSoundSystem.h"

static unsigned entered, stage, made, destroyed, activeMask;
static CSoundSystemSetup setup;
static CSoundSystem* current;
static CSteeringWorldEntry* entry;
static bool observe;
bool g_SteeringActive;
PKCCriticalSection g_lock_0143bb14;
void (FABLE_FASTCALL* g_pfnAssertHook)(const char*);

inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) {
    assert(lock==&g_lock_0143bb14 && !entered);
    ++entered;
}
inline PKCProtectionInstance::~PKCProtectionInstance() { assert(entered==1); --entered; }
inline void FABLE_FASTCALL SetSteeringWorld(void* w) { assert(!entered && w==setup.World); }
inline void FABLE_FASTCALL SetSteeringOption(int i, bool on) { assert(entered && on && (i==0 || i==1)); }
inline void FABLE_FASTCALL SetSteeringMode(int a,int b,int c) { assert(entered && a==2 && b==8 && c==1); }
inline void FABLE_STDCALL SetSteeringTimeStep(float step) { assert(entered && g_SteeringActive && step==setup.TimeStep); }
inline void FABLE_STDCALL SetSteeringRange(int lo,int hi) { assert(entered && lo==setup.RangeMin && hi==setup.RangeMax); }
inline void FABLE_FASTCALL NullAssertHook(const char*) {}
inline CLockPair_00c10100::CLockPair_00c10100() {}
inline CLockPair_00c10100::~CLockPair_00c10100() { if (observe) assert(!g_SteeringActive && stage++==4); }
inline CProcessor_00c09110::~CProcessor_00c09110() { if (observe) destroyed|=1; }
inline void* CProcessor_00c09110::Open(const unsigned short*) { abort(); return 0; }
inline CSBAgents::CSBAgents(int count) { assert(count && count==setup.AgentCount); made|=1; }
inline CSBDefaultAgents::CSBDefaultAgents(int count) { assert(count==1 && !setup.AgentCount); made|=2; }
inline CVtable_012b2f98::CVtable_012b2f98(void* p) { assert(p==current); made|=4; }
static LHA::CInitialiseMusicOptions music;
inline CSoundPlayer::CSoundPlayer(CSoundSystem*, const LHA::CInitialiseMusicOptions&, long) {}
inline CSoundPlayer::~CSoundPlayer() { if (observe) destroyed|=2; }
inline CAudioParamBlock::CAudioParamBlock(CSoundSystem* p) { assert(p==current); made|=8; }
inline CAudioParamBlock::~CAudioParamBlock() { if (observe) destroyed|=4; }
inline void CAudioParamBlock::SetSlot(unsigned long,void*,void*) { abort(); }
inline void PKCHandleBasedMemoryPool::MoveResource(void*, long, void*, void*, unsigned long) { abort(); }
inline int PKCHandleBasedMemoryPool::CanMoveResource(void*,long) { abort(); return 0; }
inline void PKCHandleBasedMemoryPool::ValidateResource(void*) { abort(); }
inline CSoundEventSet::CSoundEventSet(float,float,float) : List(0) {}
inline CSoundEventSet::~CSoundEventSet() {}
inline CFader::CFader(float step) : m_timeStep(step) {}
inline CFader::~CFader() {}
inline CSoundEventManager::CSoundEventManager(CSoundSystem* s, float a, float b, float c, float w, float h, CSteeringWorldEntry* key)
    : Owner(s), m_events(a,b,c), m_fader(1.0f)
{
    assert(s==current && key==entry && w==100 && h==100);
    assert(a==setup.A4 && b==setup.A0 && c==setup.A8);
    made|=16;
}
inline CSoundEventManager::~CSoundEventManager() { if (observe) destroyed|=8; }
inline void CSoundEventManager::SetHeadroomBits(unsigned int) { abort(); }
inline CVtable012b2ab0::CVtable012b2ab0(void* p) : m_pSource(p),m_pHelper(0) { assert(p==current); made|=32; }
#ifndef FABLE_TEST_WITH_DRIVER_RELEASE
inline CVtable012b2ab0::~CVtable012b2ab0() { if (observe) { assert(stage==2); destroyed|=16; } }
#endif
inline LHA::CDriver* CVtable012b2ab0::Add16BitDriver(void*,const LHA::C16BitDescriptor&,const LHA::CResourceOptions&) { abort(); return 0; }
inline int CVtable012b2ab0::RemoveDriver(LHA::CDriver*) { abort(); return 0; }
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
inline int CVtable_012b3ec8::IsEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ec8::IsLess(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ec8::IsKeyEqual(const void*,const void*) const { abort(); return 0; }
inline int CVtable_012b3ec8::IsKeyLess(const void*,const void*) const { abort(); return 0; }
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
#ifndef FABLE_TEST_WITH_SYSTEM_CTOR
inline
#endif
void CSoundSystem::Process() { abort(); }
#ifndef FABLE_TEST_WITH_SYSTEM_CTOR
inline
#endif
bool CSoundSystem::ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&) { abort(); return 0; }
#ifndef FABLE_TEST_WITH_SYSTEM_CTOR
inline
#endif
void CSoundSystem::EnableAtmosSystem(const LHA::CInitialiseAtmosOptions&) { abort(); }
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { abort(); return 0; }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_CTOR
inline
#endif
void CSoundSystem::EnableMusicSystem(const LHA::CInitialiseMusicOptions&) { abort(); }
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline LHA::CMusicSystem* CSoundSystem::GetMusicSystem() { abort(); return 0; }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline LHA::CEngine* CSoundSystem::GetEngine() { abort(); return 0; }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline LHA::CMixer* CSoundSystem::GetMixer() { abort(); return 0; }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline LHA::CEventTriggers* CSoundSystem::GetEventTriggers() { abort(); return 0; }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline LHA::CCustomDrivers* CSoundSystem::GetCustomDrivers() { abort(); return 0; }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_CTOR
inline
#endif
LHA::CBank* CSoundSystem::LoadBank(const unsigned short*, const LHA::CLoadBankOptions&) { abort(); return 0; }
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline void CSoundSystem::SetBankParsingBufferSize(unsigned int) { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline LHA::CDebugSystem* CSoundSystem::GetDebugSystem() { abort(); return 0; }
#endif
#ifndef FABLE_TEST_WITH_SYSTEM_SLOTS
inline void CSoundSystem::DeleteMe() { abort(); }
#endif

inline void CSoundSystem::FrameUpdate() { if (observe) assert(stage++==0); }
inline void CSoundSystem::WaitForSprite() { if (observe) assert(stage++==1); }
inline void CSoundSystem::ProcessAll() { if (observe) assert(!CustomDrivers && stage++==2); }
inline void CSoundSystem::ReleaseDevice() { if (observe) assert(stage++==3); }
#if !defined(FABLE_TEST_WITH_SYSTEM_CTOR) && !defined(TEST_CTOR)
inline CSoundSystem::CSoundSystem(CSoundSystemSetup*,CSteeringWorldEntry*)
    : Params(0),EventManager(0),Loader(0),Player(0),Atmos(0),Triggers(0),CustomDrivers(0) {}
#endif
#if !defined(FABLE_TEST_WITH_SYSTEM_DTOR) && defined(TEST_CTOR)
inline CSoundSystem::~CSoundSystem() {}
#endif

template<class T> static void require(T f) { assert(f!=0); }
static void retainFixtures()
{
    require(&CSoundSystem::FrameUpdate);
    require(&CSoundSystem::ProcessAll);
    require(&CSoundSystem::WaitForSprite);
    require(&CSoundSystem::ReleaseDevice);
    require(&SetSteeringWorld);
    require(&SetSteeringOption);
    require(&SetSteeringMode);
    require(&SetSteeringRange);
    require(&SetSteeringTimeStep);
    require(&NullAssertHook);
    PKCProtectionInstance lock(&g_lock_0143bb14);
    setup.AgentCount=1;
    CSBAgents byCount(1);
    setup.AgentCount=0;
    CSBDefaultAgents byDefault(1);
    CVtable_012b2f98 triggers(current);
    CSoundEventManager manager(current,0,0,0,100,100,0);
    CAudioParamBlock params(current);
    CVtable012b2ab0 drivers(current);
    CSoundPlayer player(current,music,44100);
    CLockPair_00c10100 locks;
    CVtable_012b1c98 list;
}

int main()
{
    union { long align; unsigned char bytes[sizeof(CSoundSystem)]; } image;
    current=reinterpret_cast<CSoundSystem*>(image.bytes);
    retainFixtures();
    for (unsigned i=0; i<64; ++i) {
        setup.AgentCount=i%4;
        setup.LimitA=2*i+1; setup.LimitB=i+2;
        setup.RangeMin=i; setup.RangeMax=i+1;
        setup.TimeStep=0.5f*i;
        setup.A0=i+4.0f; setup.A4=i*1.5f; setup.A8=0.25f*i;
        setup.World=i&1 ? &image : 0;
        entry=i&2 ? reinterpret_cast<CSteeringWorldEntry*>(&image) : 0;
        g_SteeringActive=false;
        made=destroyed=stage=0;
        CSoundSystem* p=new(image.bytes) CSoundSystem(&setup,entry);
        assert(current==p && !entered);
#ifdef FABLE_TEST_WITH_SYSTEM_SLOTS
        LHA::CSystem* api=p;
        assert(api->GetCustomDrivers()==p->CustomDrivers);
        assert((void*)api->GetEngine()==p->EventManager);
        assert((void*)api->GetEventTriggers()==p->Triggers);
        assert((void*)api->GetMusicSystem()==p->Player);
        assert((void*)api->GetMixer()==p->Params);
        assert(api->GetAtmosSystem()==p->Atmos && api->GetDebugSystem()==p->DebugSystem);
        api->SetBankParsingBufferSize(0xFFFFFFFFu-i);
        assert(p->Capacity==0xFFFFFFFFu-i);
        api->SetBankParsingBufferSize(4096);
#endif
#if defined(TEST_CTOR) || defined(FABLE_TEST_WITH_SYSTEM_CTOR)
        assert(made==(60u+(setup.AgentCount ? 1 : 2)) && g_SteeringActive);
        assert(p->LimitA==setup.LimitA && p->LimitB==setup.LimitB && p->Capacity==4096);
        assert(!p->P78 && !p->DebugSystem && !p->Player && !p->Atmos && p->CustomDrivers->m_pSource==p);
        assert(g_pfnAssertHook==NullAssertHook);
#else
        g_SteeringActive=true;
        if (i&1) p->Loader=new CProcessor_00c09110;
        if (i&2) p->Player=new CSoundPlayer(p,music,44100);
        if (i&4) p->Params=new CAudioParamBlock(p);
        if (i&8) p->EventManager=new CSoundEventManager(p,setup.A4,setup.A0,setup.A8,100,100,entry);
        if (i&16) p->CustomDrivers=new CVtable012b2ab0(p);
        if (i&32) p->Triggers=new CVtable_012b2f98(p);
#endif
#if defined(TEST_CTOR) && !defined(FABLE_TEST_WITH_SYSTEM_DTOR)
        delete p->Loader; delete p->Params; delete p->EventManager;
        delete p->Triggers; delete p->CustomDrivers;
        p->CSoundSystem::~CSoundSystem();
#else
        observe=true;
        p->CSoundSystem::~CSoundSystem();
        observe=false;
        assert(stage==6 && !g_SteeringActive);
#ifdef FABLE_TEST_WITH_SYSTEM_CTOR
        assert((destroyed&15)==13);
#else
        assert(destroyed==(i&31));
#endif
#endif
    }
    puts("00c09380_TEST PASS");
    return 0;
}
