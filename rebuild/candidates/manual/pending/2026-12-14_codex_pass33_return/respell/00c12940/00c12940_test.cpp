#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#ifdef FABLE_TEST_ACQUIRE_CHAIN
#define FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#endif
#define FABLE_RETAIL_LIBPK_EXISTING_EVENT_PASS33
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_lock_0143bb14;
static unsigned int mode;
#define check(ok) do { if (!(ok)) { printf("failure line %d, case %u\n",__LINE__,mode); exit(1); } } while(0)
static unsigned int depth,entered,left;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) : m_pSection(lock), m_tick(++depth) {
    check(lock==&g_lock_0143bb14);
    ++entered;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    check(m_tick==depth && m_pSection==&g_lock_0143bb14);
    --depth;
    ++left;
}
template<class T> static void retain(T f) { check(f!=0); }
template<class T> union Storage {
    unsigned long align;
    unsigned char bytes[sizeof(T)];
    T* clear() { memset(bytes,0,sizeof(bytes)); return reinterpret_cast<T*>(bytes); }
};
static CSoundEventManager* manager;
static CDriver* driver;
static CPKVoiceParams* voice;
static CSample* sample;
static CSoundEvent* result;
static long supplied, flags;

// Supply the imported function pointer at its normal C linkage.
static int draws, roll, spread;
static int __cdecl controlledRandom() {
    check(depth!=0 && draws<2);
    return draws++ ? spread : roll;
}
extern "C" int (__cdecl* _imp__rand)() = controlledRandom;
static unsigned int initialized, applied, searched, acquired, played, active, promoted;
static unsigned int importance;
static long id;
static CSoundEvent* slot;
static const CSoundPlayParameters* source;
inline CSoundPlayParameters::CSoundPlayParameters() { memset(this,0,sizeof(*this)); }
inline void CSoundPlayParameters::Initialise() { ++initialized; GainCode=33; }
inline void CSoundPlayParameters::SetGain(float value) { GainCode=static_cast<unsigned char>(value*8); }
inline void CSoundPlayParameterOverride::ApplyTo(CSoundPlayParameters& p) const {
    check(depth && this==&voice->Overrides && &p!=source);
    check(p.GetGain()==(source?17:33)*0.125f);
    ++applied;
    p.SetPriority(importance);
    p.SetGain(6.25f);
}
inline float CSoundPlayParameters::GetProbability() const {
    check(GainCode==50);
    return (mode&1)?0.5f:((mode&2)?0.0f:-0.5f);
}
inline unsigned int CSoundPlayParameters::GetGroup() const { return 53; }
inline unsigned int CSoundPlayParameters::GetPriority() const { return PriorityCode; }
inline void CSoundPlayParameters::SetPriority(unsigned int n) { PriorityCode=static_cast<unsigned short>(n); if (n==1) ++promoted; }
inline bool CSoundPlayParameters::GetInterruptable() const { return (mode&4)!=0; }
inline bool CSoundPlayParameters::GetStreamed() const { return (mode&8)!=0; }
inline float CSoundPlayParameters::GetGain() const { return GainCode*0.125f; }
inline float CSoundPlayParameters::GetPitch() const { return 1.25f; }
inline float CSoundPlayParameters::GetPitchVar() const { return (mode&16)?0.25f:0.0f; }
inline float CSoundPlayParameters::GetMinDist() const { return 3.5f; }
inline float CSoundPlayParameters::GetMaxDist() const { return 18.0f; }
inline int CSoundPlayParameters::GetLoopCount() const { return -17; }
inline unsigned short CSoundPlayParameters::GetGainSendFaders() const { return 0xaa55; }
inline unsigned short CSoundPlayParameters::GetPitchSendFaders() const { return 0x55aa; }
inline bool CPKVoiceParams::GetTrackBit0() const { return (WhichCallbacks&1)!=0; }
inline bool CPKVoiceParams::GetTrackBit1() const { return (WhichCallbacks&2)!=0; }
inline bool CPKVoiceParams::GetTrackBit2() const { return (WhichCallbacks&4)!=0; }
inline int CSoundEventManager::CheckExisting(CSoundSample* s,long d,long group,long emitter,long interruptable,unsigned long priority) {
    ++searched;
    check(depth && this==manager && s==reinterpret_cast<CSoundSample*>(sample) && d==reinterpret_cast<long>(driver) && group==53);
    check(emitter==91 && interruptable==((mode&4)!=0) && priority==importance);
    return (mode&32)?1:0;
}
#ifdef FABLE_TEST_ACQUIRE_CHAIN
static void* dispatch[2];
static unsigned tries;
static CSoundEvent* FABLE_FASTCALL takeEvent(PKCFrallocStatic<CSoundEvent>* pool,void*) {
    check(pool==&manager->m_events.Events && depth && tries<3);
    if(!tries) ++acquired;
    ++tries;
    unsigned stage=(mode>>1)&3;
    if(stage>2) stage=2;
    return (mode&64) && tries==stage+1 ? slot : 0;
}
inline void CSoundEventManager::UpdateItems() { check(manager==this && tries==1); }
inline CSoundEvent* CSoundEventSet::FindItem(unsigned long priority) {
    check(this==&manager->m_events && depth && tries==2 && priority==(importance?importance:1));
    return (mode&8)?slot:0;
}
inline void CSoundEvent::Stop(CSoundEventManager* m) {check(m==manager && this==slot && tries==2);}
#else
inline CSoundEvent* CSoundEventManager::AcquireEvent(unsigned long priority) {
    ++acquired;
    check(this==manager && depth && priority==(importance?importance:1));
    return (mode&64)?slot:0;
}
#endif
inline CSoundPosition::CSoundPosition() : Relative(false) {}
inline SPKPlaybackRequest::SPKPlaybackRequest() : Is3D(0) {}
inline void CSoundEvent::Initialise(CSoundEventManager* owner,long eventID,long userData,long priority,
                                    CSample* s,CDriver* d,long group,long emitter,long interruptable,
                                    const SPKPlaybackRequest* request,const SEventKey* key,const SVoiceLevels* levels,
                                    bool t0,bool t1,bool t2,bool streamed) {
    ++played;
    check(depth && this==slot && owner==manager && eventID==id && userData==95);
    check(priority==long(importance?importance:1) && s==sample && d==driver);
    check(group==53 && emitter==91 && interruptable==((mode&4)!=0));
    check(key->m_flags==flags && key->m_delay==-17);
    check(request->Is3D==unsigned(voice->Is3D) && request->Pan==voice->Pan);
    check(request->MinDistance==3.5f && request->MaxDistance==18.0f);
    check(request->Position.Relative==voice->Position.Relative);
    check(request->Position.Position.X==1 && request->Position.Position.Y==-5 && request->Position.Position.Z==8);
    check(request->m_userData==99 && request->m_callback==141);
    check(levels->Gain==6.25f && levels->VoiceGain==0.25f && levels->VoicePitch==1.5f);
    check(levels->GainSendFaders==0xaa55 && levels->PitchSendFaders==0x55aa);
    check(levels->Pitch==((mode&16)?(spread?1.5f:1.0f):1.25f));
    check(t0==((voice->WhichCallbacks&1)!=0) && t1==((voice->WhichCallbacks&2)!=0));
    check(t2==((voice->WhichCallbacks&4)!=0) && streamed==((mode&8)!=0));
}
inline long CSoundEvent::IsActive() const {
    ++active;
    check(this==slot && depth);
    return (mode&128)?1:0;
}
int main() {
    { PKCProtectionInstance probe(&g_lock_0143bb14); SPKPlaybackRequest request; }
    Storage<CSoundEventManager> host;
    Storage<CDriver> driverData;
    Storage<CPKVoiceParams> params;
    Storage<CSample> sound;
    Storage<CSoundEvent> event;
    manager=host.clear();
    driver=driverData.clear();
    voice=params.clear();
    sample=sound.clear();
    driver->m_pSample=sample;
    slot=event.clear();
    voice->EmitterId=91; voice->UserData=95;
    voice->Gain=0.25f; voice->Pitch=1.5f;
    voice->Pan=-0.25f;
    voice->Position.Position.X=1; voice->Position.Position.Y=-5; voice->Position.Position.Z=8;
    voice->Unrecovered48=99; voice->Unrecovered4c=141;
    CSoundPlayParameters values;
    values.SetGain(2.125f);
    retain(&CSoundPlayParameters::Initialise);
    retain(&CSoundPlayParameterOverride::ApplyTo);
    retain(&CSoundPlayParameters::GetProbability);
    retain(&CSoundPlayParameters::GetGroup);
    retain(&CSoundPlayParameters::GetPriority);
    retain(&CSoundPlayParameters::SetPriority);
    retain(&CSoundPlayParameters::GetInterruptable);
    retain(&CSoundPlayParameters::GetStreamed);
    retain(&CSoundPlayParameters::GetGain);
    retain(&CSoundPlayParameters::GetPitch);
    retain(&CSoundPlayParameters::GetPitchVar);
    retain(&CSoundPlayParameters::GetMinDist);
    retain(&CSoundPlayParameters::GetMaxDist);
    retain(&CSoundPlayParameters::GetLoopCount);
    retain(&CSoundPlayParameters::GetGainSendFaders);
    retain(&CSoundPlayParameters::GetPitchSendFaders);
    retain(&CPKVoiceParams::GetTrackBit0);
    retain(&CPKVoiceParams::GetTrackBit1);
    retain(&CPKVoiceParams::GetTrackBit2);
    retain(&CSoundEventManager::CheckExisting);
#ifdef FABLE_TEST_ACQUIRE_CHAIN
    retain(&CSoundEventManager::UpdateItems);
    retain(&CSoundEventSet::FindItem);
    retain(&CSoundEvent::Stop);
    dispatch[1]=reinterpret_cast<void*>(takeEvent);
    *reinterpret_cast<void***>(&manager->m_events.Events)=dispatch;
#endif
    retain(&CSoundEventManager::AcquireEvent);
    retain(&CSoundEvent::Initialise);
    retain(&CSoundEvent::IsActive);

    for (mode=0;mode<65536;++mode) {
#ifdef FABLE_TEST_ACQUIRE_CHAIN
        tries=0;
#endif
        draws=0;
        roll=(mode&16384)?32767:0;
        spread=(mode&32768)?32767:0;
        initialized=applied=searched=acquired=played=promoted=active=0;
        voice->WhichCallbacks=(mode>>8)&7;
        voice->Is3D=(mode>>8)&1;
        voice->Position.Relative=(mode&512)!=0;
        flags=mode*53;
        importance=(mode&2048)?7:0;
        supplied=-100;
        long* suppliedID=(mode&4096)?&supplied:0;
        manager->m_nextId=741;
        id=suppliedID?supplied:741;
        source=(mode&8192)?&values:0;
#ifdef FABLE_TEST_DRIVER_START
        driver->Params=values;
        source=&driver->Params;
        result=manager->StartEvent(driver,flags,voice,suppliedID);
        check(entered==(mode+1)*2+1);
#else
        result=manager->StartEvent(sample,source,flags,driver,voice,suppliedID);
        check(entered==mode+2);
#endif
        check(!depth && entered==left && applied==1 && initialized==unsigned(!source));
        check(values.GetGain()==2.125f && (!source || source->GetGain()==2.125f));
        check(searched==unsigned((mode&1) && roll<32767));
        check(draws==int((mode&1)+played));
        check(acquired==unsigned(searched && (mode&32)));
        check(promoted==unsigned(acquired && !importance));
        check(played==unsigned(acquired && (mode&64)) && active==played);
        check(result==((played && (mode&128))?slot:0));
        check(supplied==-100 && manager->m_nextId==741+int(played && !suppliedID));
    }
    puts("00c12940_TEST PASS (65536 event requests)");
    return 0;
}
