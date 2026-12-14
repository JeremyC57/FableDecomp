#ifndef FABLE_LIBPK_CSOUNDEVENTMANAGER_H
#define FABLE_LIBPK_CSOUNDEVENTMANAGER_H
#include "libpk/PKCHandleBasedMemoryPool.h"
#ifdef FABLE_RETAIL_LIBPK_CSOUNDEVENTMANAGER_FADER
#include "libpk/CFader.h"
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#include "engine/C3DVector.h"
#endif
#include "rebuild_abi.h"
#include <stddef.h>
// Descriptive shared libpk type; existing00C26090 model and native00C262E0.
// Layout: native00C26260/00C262E0 address the embedded pool at+360.
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_CHECK_EXISTING_PASS23
#include "libpk/CSoundEventList.h"
class CSoundSample;
#endif
#if defined(FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32) && !defined(FABLE_RETAIL_AMBIENT_EVENT_PASS32)
#include "libpk/CSoundEventStartParams.h"
#elif defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS)
// R-NFB20-2 (b) layout branch (run sndown, rows 0x00C11D00 ctor / 0x00C13470 dtor): the members those two rows construct and destroy,
// at the offsets of the retail stores. The includer also defines FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE (the +0x2C set's QAE ctor / dtor,
// R-NFB21-1), FABLE_RETAIL_CFADER_CTOR_DTOR (the +0x7D8 fader) and, to destroy the +0x7BC resources, FABLE_RETAIL_CAUDIORESOURCES_DTOR.
// Only slot 0 of the 37-slot table 0x012B2748 is declared (later slots: F-NFB20-2); the owner, helper and timer classes are
// forward-declared, each row completes the ones it uses. Descriptive member names (libpk has no PDB or RTTI).
#include "libpk/CSoundEventSet.h"
#include "libpk/CFader.h"
#include "libpk/CAudioResources.h"
#include "engine/C3DVector.h"
struct CSoundSystem;                                     // the owner (libpk/CSoundSystem.h; nfb22)
struct CSteeringWorldEntry;
struct CVtable_012b4030;                                 // +0x7B4 helper: ctor 0x00C26E90, implicit dtor (worker queue +0xC, 0x00C14560)
struct CVtable_012b401c;                                 // +0x7B8 helper: ctor 0x00C26A30, implicit dtor (worker queue +0xC, 0x00C14630)
class CTimerHost;                                        // +0x7C4: ctor 0x00C25B10 (0x18 bytes), dtor 0x00C25C20
struct CSoundEventManager {                              // vtable 0x012B2748
 virtual void SetHeadroomBits(unsigned int);             // slot 0 (0x00C10B30), LHA::CEngine slot 0 (R-NFB20-1)
 CSoundEventManager(CSoundSystem*,float,float,float,float,float,CSteeringWorldEntry*);   // 0x00C11D00
 ~CSoundEventManager();                                  // 0x00C13470 (not virtual, R-NFB17-1)
 void Shutdown();                                        // 0x00C123B0 (landed spelling; table slot 19)
 CSoundSystem* Owner;                                    // +0x004 (rate float at its +0x70)
 C3DVector ListenerPosition;                             // +0x008 (0,0,0)
 C3DVector ListenerFront;                                // +0x014 (0,1,0)
 C3DVector ListenerTop;                                  // +0x020 (0,0,1)
 CSoundEventSet m_events;                                // +0x02C
 unsigned char Unrecovered7b0[4];                        // +0x7B0 (not stored by the ctor)
 CVtable_012b4030* HelperA;                              // +0x7B4
 CVtable_012b401c* HelperB;                              // +0x7B8
 CAudioResources* Resources;                             // +0x7BC, constructed in 00C11D00
 float Gain;                                             // +0x7C0 (1.0)
 CTimerHost* Timer;                                      // +0x7C4 (50 Hz, the resources as its target)
 long Member7c8;                                         // +0x7C8
 long Member7cc;                                         // +0x7CC
 float Width;                                            // +0x7D0
 float Height;                                           // +0x7D4
 CFader m_fader;                                         // +0x7D8 (1000 / owner rate)
 bool Flag828;                                           // +0x828
 long State[21];                                         // +0x82C
 long Member880;                                         // +0x880
 bool Member884;                                         // +0x884
 bool HemisphereMirroringEnabled;                        // +0x885
 long Member888;                                         // +0x888 (500)
 long m_nextId;                                          // +0x88C
};
FABLE_STATIC_ASSERT_AT(62, offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT_AT(63, offsetof(CSoundEventManager,HelperA)==0x7b4);
FABLE_STATIC_ASSERT_AT(64, offsetof(CSoundEventManager,m_fader)==0x7d8);
FABLE_STATIC_ASSERT_AT(65, offsetof(CSoundEventManager,m_nextId)==0x88c);
#else
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventSet.h"
#if defined(FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23) || defined(FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23)
#include "engine/C3DVector.h"
#endif
#include "libpk/CStreamSoundBank.h"
#include "engine/LHA_CEngine.h"
#ifdef FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
#include "engine/LHA_CEventPlayOptions.h"
namespace LHA {
class CEventParamsCallback {
public:
 virtual void GetParams(unsigned int, float*, float*, CVector*, float*) = 0;
};
}
#endif
#include "libpk/CPKVoiceParams.h"
#ifdef FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
struct CAudioResources;
#endif
struct Input;
struct CSoundPosition;
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
// P50STREAM opt-in (row 0x00C12E50): slot 14 is the LHA::CEngine bank overload of PlayEvent (Ego_r / FableWin type records,
// see CSoundEventManager_PlayEvent_00c12e50 NOTES), and the driver overload of StartEvent 0x00C12CD0 in its landed spelling.
#include "engine/LHA_CBank.h"
namespace LHA { class CEventPlayOptions; }
#ifdef FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
struct CDriver;
namespace LHA { class CET; }
struct SObjectKey_00c196a0;
struct CSoundDriverList {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual long IsValid(unsigned long) = 0;
    virtual unsigned long GetCount() = 0;
    virtual void Slot6() = 0;
    virtual CDriver* GetItem(unsigned long) = 0;
};
struct CObject_00c196a0 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual CSoundDriverList* GetList() = 0;
};
struct CObjectMap_00c196a0 {
    CObject_00c196a0* Find(const SObjectKey_00c196a0*);
};
struct CSoundSystem {
    unsigned char Unrecovered00[0x68];
    CObjectMap_00c196a0* EventMap;
};
#endif
struct CDriver;
struct CSoundEvent;
#else
class CSoundEvent;
#endif
// First15native virtual entries012B2748..012B2780; later unused entries omitted.
// Slots +08 and +24 match the LHA::CEngine interface in both original PDBs.
struct CSoundEventManager {
#ifdef FABLE_RETAIL_AMBIENT_EVENT_PASS32
 long Play(long sound, long flags, const CPKVoiceParams* params);
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS
 // R-NFB20-1 opt-in (run nfb20, row 0x00C10B30): slot 0 is LHA::CEngine::SetHeadroomBits(unsigned int), vftable offset 0 in Ego_r
 // TPI 0x62cc0 and FableWin TPI 0x70bec; retail CSoundManagerLH::SetHeadroomBits 0x00A3E330 reaches it through CSystem::GetEngine.
 virtual void SetHeadroomBits(unsigned int);                          // 0x00C10B30
#else
 virtual void AddToWorld(void*);
#endif
 virtual void SetMember888(long);
#ifdef FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
    void ResumeWaitingEvents(CSample*);
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    CPhysicalPlayer* GetPhysicalPlayer(unsigned long);
#endif
#endif
 virtual void EnableHRTFHemisphereMirroring(bool);
#ifdef FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
 virtual void SetEventParamsCallback(LHA::CEventParamsCallback* callback);
#else
 virtual void SetMember7cc(long);
#endif
 virtual void* GetWorldSelection();
 virtual void* FindInWorld(void*);
 virtual void SetMember884(unsigned char);
 virtual void SetWorldGain(float);
 virtual float GetWorldGain();
 virtual int SetOutputConfig(LHA::CEngine::EOutputConfigs);
 virtual int IsWorldRunning();
 virtual long SetWorldState(void*);
 virtual void SetListenerFrame(const CSoundPosition*,const CSoundPosition*,const CSoundPosition*);
 virtual void SetListenerPosition(const CSoundPosition*);
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
 virtual int PlayEvent(LHA::CBank&,unsigned int,unsigned int,const LHA::CEventPlayOptions&); // 0x00C12E50
#ifdef FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
 // LHA::CEngine slots 15 and 16, Ego_r 0x62CC0 / FableWin 0x70BEC.
 virtual int PlayEvent(LHA::CDriver*,float,const LHA::CEventPlayOptions&);
 virtual int PlayEvent(const LHA::CET&,const LHA::CEventPlayOptions&);
 long PlaySoundList(CObject_00c196a0*,const LHA::CEventPlayOptions&);
 long PlaySoundList(CObject_00c196a0*,const CPKVoiceParams*);
#endif
#else
 virtual long PlayStreamed(CStreamSoundBank*,long,unsigned long,const Input*);
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
 // Descriptive libpk ABI continuation. Native table012B2748 slots15..27;
 // no original library PDB names. Opaque resource selectors stay void pointers.
 // Evidence: position-row NAMING_EVIDENCE and native callee/dispatch records.
 virtual long PlaySample(void*,long,const Input*); // C12D50, ret12, calls PlayDriver.
 virtual long PlaySelectedResource(const void*,const Input*); // C133D0, ret8.
 virtual long FindPlayingSelectedResource(const void*,const void*); // C11AC0, ret8.
 virtual long FindPlayingSample(const void*,void*); // C119D0, ret8, keyed sample lookup.
 virtual void StopAllEvents(); // C123B0, event and pooled-resource walks.
 virtual void StopEventsWithField24(void*); // C12520, pointer identity filter.
 virtual void StopEventsWithField10(void*); // C12460, pointer identity filter.
 virtual void ResetEvent(long); // C11330 forwards event slot1, then world update.
 virtual void ResetEventPlayback(long); // C114B0 forwards event slot4.
 virtual void SetEventPan(long,float); // C115D0 forwards event slot7.
#ifdef FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
 // LHA::CEngine slot 25, Ego_r 0x62CA8 and FableWin 0x70BD4.
 virtual void EventSetGain(unsigned int,float);
#else
 virtual void SetEventGain(long,float); // C113B0 forwards event slot2.
#endif
 virtual void SetEventPlaybackParameter(long,float); // C11430 forwards event slot3.
 virtual void SetEventPosition(long,const C3DVector&); // C11520 forwards slots8 and5.
#endif
#if defined(FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23) || defined(FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23)
 unsigned char Unrecovered04[4];
 C3DVector ListenerPosition,ListenerFront,ListenerTop;
#else
#ifdef FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
 CSoundSystem* Owner;
 unsigned char Unrecovered08[0x24];
#else
 unsigned char Unrecovered04[0x28];
#endif
#endif
 CSoundEventSet m_events;
#if defined(FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES)
 unsigned char Unrecovered7b0[8];
 long StreamOwner;
 CAudioResources* Resources;                            // +7BC, constructed in 00C11D00
 unsigned char Unrecovered7c0[0xC5];
 bool HemisphereMirroringEnabled;
 unsigned char Unrecovered886[6];
#elif defined(FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23)
 // Combined independently proven streamed/listener fields; existing profiles unchanged.
 unsigned char Unrecovered7b0[8];
 long StreamOwner;
 unsigned char Unrecovered7bc[0xc9];
 bool ListenerValid;
 unsigned char Unrecovered886[6];
#elif defined(FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23)
 // NativeC1C48D ListenerValid885, same manager used by independentC1C280.
 unsigned char Unrecovered7b0[0xd5];
 bool ListenerValid;
 unsigned char Unrecovered886[6];
#else
 unsigned char Unrecovered7b0[8];
 long StreamOwner;
#ifdef FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
 unsigned char Unrecovered7bc[0x10];
 LHA::CEventParamsCallback* EventParamsCallback; // +7CC, set by manager slot 3
 unsigned char Unrecovered7d0[0xbc];
#else
 unsigned char Unrecovered7bc[0xd0];
#endif
#endif
 long m_nextId;
 CSoundEvent* PlayDriver(void*,long,const CPKVoiceParams*,long);
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR
 // R-NFB17-1 opt-in (run sndsys, row 0x00C09380 / 0x00C09810): the destructor 0x00C13470 is NOT virtual. Vtable 0x012B2748 has no
 // deleting-destructor slot, ~CSoundSystem 0x00C09380 calls it directly before operator delete (0x00C09418), and the unreferenced
 // ??_GCSoundEventManager@@QAEPAXI@Z 0x00C09810 is the pick-any copy that delete emits. Declaration only.
 ~CSoundEventManager();                                              // 0x00C13470
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
 CSoundEvent* StartEvent(CDriver*,long,const CPKVoiceParams*,long*);   // 0x00C12CD0 (landed self spelling)
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_STOPFIELD18
 // NF63 (round 7, row 0x00C120A0): the non-virtual sibling of StopEventsWithField10 / StopEventsWithField24 (slots 21 / 20): under the
 // module lock, every active pooled event whose +0x18 key is the argument is stopped. No caller or table reference in retail;
 // descriptive name in the header's spelling. Declaration only.
 void StopEventsWithField18(void*);                                   // 0x00C120A0
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_UPDATEPLAYBACKS
 // NF63 (round 7, row 0x00C11F50): the playback-slot walk (called by 0x00C1C110) and the pending-item pass it ends with (catalog
 // CSoundEventManager::AssignPendingItems 0x00C10CD0; also called by the landed 0x00C11330 / 0x00C12880). Descriptive names (libpk has
 // no PDB). Declarations only.
 void UpdatePlaybacks();                                              // 0x00C11F50
 void AssignPendingItems();                                           // 0x00C10CD0
#endif
};
#else
struct CSoundEventManager {
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_CHECK_EXISTING_PASS23
    // Layout: native C1127A/80 uses embedded keyed list+1f4; existing pool remains+360.
    unsigned char OpaqueManagerPrefix[0x1f4];
    CSoundEventList ListeningEvents;
    unsigned char OpaqueManagerMiddle[0x360-0x1fc];
    int CheckExisting(CSoundSample*,long,long,long,long,unsigned long);
#else
    unsigned char OpaqueManagerPrefix[0x360];
#endif
    PKCHandleBasedMemoryPool m_pool;
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR
    // R-NFB17-1 opt-in (run sndsys, row 0x00C09380 / 0x00C09810): the destructor 0x00C13470 is NOT virtual. Vtable 0x012B2748 has no
    // deleting-destructor slot, ~CSoundSystem 0x00C09380 calls it directly before operator delete (0x00C09418), and the unreferenced
    // ??_GCSoundEventManager@@QAEPAXI@Z 0x00C09810 is the pick-any copy that delete emits. Declaration only.
    ~CSoundEventManager();                                              // 0x00C13470
#endif
#ifdef FABLE_RETAIL_LIBPK_CSOUNDEVENTMANAGER_FADER
    // Opt-in (landing gm, row 0x00C11700): the fader at +0x7D8 (constructed by 0x00C11D00 with CFader::CFader 0x00C26010,
    //   destroyed by 0x00C13470) and its one forwarder. Descriptive names (libpk has no PDB or RTTI).
    unsigned char m_7b0[0x7d8 - 0x7b0];         // +0x7B0 (the two worker parts +0x7B4 / +0x7B8, resources +0x7BC, ...)
    CFader m_fader;                             // +0x7D8
    float GetFaderOutput() const;               // 0x00C11700
#endif
};
FABLE_STATIC_ASSERT_AT(12, offsetof(CSoundEventManager,m_pool)==0x360);
#ifdef FABLE_RETAIL_LIBPK_CSOUNDEVENTMANAGER_FADER
FABLE_STATIC_ASSERT_AT(24, offsetof(CSoundEventManager,m_7b0)==0x7b0);
FABLE_STATIC_ASSERT_AT(25, offsetof(CSoundEventManager,m_fader)==0x7d8);
#endif
#endif // STREAMED_PASS23
#endif // FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS
#endif
