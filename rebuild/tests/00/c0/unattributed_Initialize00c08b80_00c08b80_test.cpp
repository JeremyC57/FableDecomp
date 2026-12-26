#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"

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
inline void CSoundSystem::Process() { abort(); }
inline bool CSoundSystem::ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&) { abort(); return 0; }
inline LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { abort(); return 0; }
inline void CSoundSystem::EnableMusicSystem(const LHA::CInitialiseMusicOptions&) { abort(); }
inline LHA::CMusicSystem* CSoundSystem::GetMusicSystem() { abort(); return 0; }
inline LHA::CEngine* CSoundSystem::GetEngine() { abort(); return 0; }
inline LHA::CMixer* CSoundSystem::GetMixer() { abort(); return 0; }
inline LHA::CEventTriggers* CSoundSystem::GetEventTriggers() { abort(); return 0; }
inline LHA::CCustomDrivers* CSoundSystem::GetCustomDrivers() { abort(); return 0; }
inline LHA::CBank* CSoundSystem::LoadBank(const unsigned short*, const LHA::CLoadBankOptions&) { abort(); return 0; }
inline void CSoundSystem::SetBankParsingBufferSize(unsigned int) { abort(); }
inline LHA::CDebugSystem* CSoundSystem::GetDebugSystem() { abort(); return 0; }
inline void CSoundSystem::DeleteMe() { abort(); }

// What the row writes and reads of the atmosphere system: the constructor's parameters and the map system's +0xD0. The row itself uses the class of
// libpk/CSoundAtmos.h (0xA4 bytes); its lists and 18 virtual functions would need stand-ins here that nothing calls.
struct PKCDeferredBank {
    struct MapOwner { unsigned char State[0xd0]; LHA::CGameMap* GameMap; };
    PKCDeferredBank(CSoundSystem*, const LHA::CInitialiseAtmosOptions&, int);
    unsigned char Head[8];
    MapOwner* Owner;
    unsigned char State[0x98];
};
static PKCDeferredBank::MapOwner mapOwner;
static LHA::CInitialiseAtmosOptions config;
inline PKCDeferredBank::PKCDeferredBank(CSoundSystem* p,const LHA::CInitialiseAtmosOptions& options,int n)
    : Owner(&mapOwner)
{
    if (p) {
        assert(entered && p==current && n==p->LimitA && &options==&config && options.GameMap);
        mapOwner.GameMap=options.GameMap;
        ++made;
    }
}

int main()
{
    { PKCProtectionInstance guard(&g_lock_0143bb14); }
    PKCDeferredBank fixture(0,config,0);
    for (unsigned i=0;i<4096;++i) {
        CSoundSystem owner(0,0);
        current=&owner;
        LHA::CSystem* api=&owner;
        made=0;
        owner.Atmos=0;
        owner.LimitA=(int)i-2048;
        config.GameMap=0;
        api->EnableAtmosSystem(config);
        assert(!owner.Atmos && !made && !entered);
        config.GameMap=reinterpret_cast<LHA::CGameMap*>(&config);
        api->EnableAtmosSystem(config);
        LHA::CAtmosSystem* created=owner.Atmos;
        assert(created && made==1 && !entered);
        config.GameMap=(i&1) ? reinterpret_cast<LHA::CGameMap*>(&owner) : 0;
        api->EnableAtmosSystem(config);
        assert(made==1 && owner.Atmos==created && mapOwner.GameMap==config.GameMap);
        delete reinterpret_cast<PKCDeferredBank*>(created);
        assert(!entered);
    }
    puts("00c08b80_TEST PASS 4096");
    return 0;
}
