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
// Descriptive shared libpk type; existing00C26090 model and native00C262E0. Layout: native00C26260/00C262E0 address the embedded pool at+360.
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_CHECK_EXISTING_PASS23
#include "libpk/CSoundEventList.h"
class CSoundSample;
#endif
#if defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE)
// F-NFB20-2 opt-in (naming follow-on g01, 2026-12-14): the manager as the implementation of LHA::CEngine. All 37 slots of table 0x012B2748 carry the method names, vftable offsets and parameter lists of LHA::CEngine in Ego_r.pdb (LF_CLASS 0x62CC0, field list
// 0x62CBF) and FableWin.pdb (the same names at the same offsets); every retail slot's `ret N` agrees with its record
// (rebuild/candidates/manual/pending/2026-12-14_naming_followon/g01/SLOTS.tsv). The class name stays descriptive (libpk has no PDB or
// RTTI). This branch names no other libpk class: the event set and the fader are storage, and a row that needs them casts to its own
// view. The members are the ones the slot bodies read or write, at the offsets of the R-NFB20-2 (b) layout below. Rows that construct or destroy the manager do not define this macro.
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_LHA_CENGINE_INTERFACE
#define FABLE_RETAIL_CFADER_STEPS
#include "libpk/CFader.h"
#endif
#include "engine/LHA_CEngine.h"
#include "engine/LHA_CEventPlayOptions.h"
#include "engine/LHA_CBank.h"
namespace LHA { class CEventParamsCallback; class CCaptureOutput; class CET; class CReverbParameters; }
struct CSoundSystem;
struct CAudioResources;
struct CSoundEventManager {                              // vtable 0x012B2748
 virtual void SetHeadroomBits(unsigned int);                                          // +0   0x00C10B30
 virtual void SetCodaMonitorAllowedPostStopTailDurationMS(unsigned int);              // +4   0x00C10B00
 virtual void EnableHRTFHemisphereMirroring(bool);                                    // +8   0x00C10A90
 virtual void SetEventParamsCallback(LHA::CEventParamsCallback*);                     // +12  0x00C10C80
 virtual int GetSampleRate();                                                         // +16  0x00C10BA0
 virtual int SetCaptureOutputCallback(LHA::CCaptureOutput*);                          // +20  0x00C10C10
 virtual void SetInterruptBehaviourIncorporatesPriority(bool);                        // +24  0x00C11200
 virtual void SetPlatform2DGain(float);                                               // +28  0x00C11120
 virtual float GetPlatform2DGain();                                                   // +32  0x00C11150
 virtual int SetOutputConfig(LHA::CEngine::EOutputConfigs);                           // +36  0x00C10D40
 virtual LHA::CEngine::EOutputConfigs GetOutputConfig();                              // +40  0x00C10DB0
 virtual int SetRolloffCurve(float);                                                  // +44  0x00C10DD0
 virtual void SetListenerSpatialData(const LHA::CVector&,const LHA::CVector&,const LHA::CVector&); // +48 0x00C10FE0
 virtual void SetListenerPos(const LHA::CVector&);                                    // +52  0x00C110A0
 // VC7.1 lays the overloads of one name out in reverse declaration order, so each group is declared last slot first.
 virtual int PlayEvent(const LHA::CET&,const LHA::CEventPlayOptions&);                // +64  0x00C133D0
 virtual int PlayEvent(LHA::CDriver*,float,const LHA::CEventPlayOptions&);            // +60  0x00C12D50
 virtual int PlayEvent(LHA::CBank&,unsigned int,unsigned int,const LHA::CEventPlayOptions&); // +56 0x00C12E50
 virtual int FindEvent(unsigned int,LHA::CDriver*);                                   // +72  0x00C119D0
 virtual int FindEvent(unsigned int,const LHA::CET&);                                 // +68  0x00C11AC0
 virtual void StopAllEvents();                                                        // +76  0x00C123B0
 virtual void StopEmitterEvents(unsigned int);                                        // +80  0x00C12520
 virtual void StopEventsWithUserData(unsigned int);                                   // +84  0x00C12460
 virtual void EventStop(unsigned int);                                                // +88  0x00C11330
 virtual void EventRelease(unsigned int);                                             // +92  0x00C114B0
 virtual void EventSetPan(unsigned int,float);                                        // +96  0x00C115D0
 virtual void EventSetGain(unsigned int,float);                                       // +100 0x00C113B0
 virtual void EventSetPitch(unsigned int,float);                                      // +104 0x00C11430
 virtual void EventSet3DPos(unsigned int,const LHA::CVector&);                        // +108 0x00C11520
 virtual float EventGetPosition(unsigned int,int&);                                   // +112 0x00C11650
 virtual int EventGetState(unsigned int);                                             // +116 0x00C11C00
 virtual unsigned int GetWaitingEventCount();                                         // +120 0x00C125E0
 virtual unsigned int GetPlayingEventCount();                                         // +124 0x00C12680
 virtual void SetReverbTailWaitTimeMS(float);                                         // +128 0x00C11710
 virtual void SetReverbFadeUpTimeMS(float);                                           // +132 0x00C11780
 virtual void SetReverbFadeDownTimeMS(float);                                         // +136 0x00C117F0
 virtual bool SetReverbParameters(const LHA::CReverbParameters&);                     // +140 0x00C11860
 virtual void SetReverbLevel(float,float);                                            // +144 0x00C118E0
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_SETLISTENERPOS_ONE
 // Opt-in (rows 0x00C10E50, 0x00C10F40, 0x00C10FE0, 0x00C110A0): the two overloads that slots 12 and 13 hand on to. Declarations only.
 void SetListenerSpatialData(const C3DVector& position, const C3DVector& front, const C3DVector& top);   // 0x00C10E50
 void SetListenerPos(const C3DVector& position);                                                       // 0x00C10F40
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAY_ONE
 long Play(long soundID, long flags, const struct CPKVoiceParams* params);                               // opt-in (rows 0x00C621B0 and 0x00C62530): 0x00C13140. Declaration only.
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_ASSIGN_PENDING   // opt-in: the pending-item pass (row 0x00C11330)
 void AssignPendingItems();                                                          // 0x00C10CD0
#endif
 CSoundSystem* Owner;                                    // +0x004
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_LISTENER_ONE
 C3DVector ListenerPosition, ListenerFront, ListenerTop; // +0x008 (opt-in: needs engine/C3DVector.h first)
#endif
#ifndef FABLE_RETAIL_CSOUNDEVENTMANAGER_LISTENER_ONE
 unsigned char Listener[0x24];                           // +0x008 position, front, top
#endif
 unsigned char EventSetStorage[0x784];                   // +0x02C the event set (libpk/CSoundEventSet.h)
 unsigned char Unrecovered7b0[0xC];                      // +0x7B0, the two helper pointers at +0x7B4 / +0x7B8
 CAudioResources* Resources;                             // +0x7BC
 float Platform2DGain;                                   // +0x7C0 (SetPlatform2DGain / GetPlatform2DGain)
 void* Timer;                                            // +0x7C4
 unsigned long Member7c8;                                // +0x7C8 (SetRolloffCurve sets bits 1 and 2)
 LHA::CEventParamsCallback* EventParamsCallback;         // +0x7CC (SetEventParamsCallback)
 float Width, Height;                                    // +0x7D0
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
 // Opt-in (EVENT_UPDATE_1, 2026-12-23): the reverb members with their types, and the reverb step of Update 0x00C12880. Descriptive names.
 CFader m_fader;                                         // +0x7D8
 bool ReverbParametersChanged;                           // +0x828 (SetReverbParameters)
 LHA::CReverbParameters ReverbParameters;                // +0x82C
 void UpdateReverb();                                    // 0x00C12040
 void UpdatePlaybackReverbLevels();                      // 0x00C12000
#else
 unsigned char FaderStorage[0x50];                       // +0x7D8 the fader (libpk/CFader.h)
 bool ReverbParametersChanged;                           // +0x828 (SetReverbParameters)
 long ReverbParameters[21];                              // +0x82C (SetReverbParameters copies 84 bytes)
#endif
 long Member880;                                         // +0x880
 bool InterruptBehaviourIncorporatesPriority;            // +0x884
 bool HemisphereMirroringEnabled;                        // +0x885
 unsigned int CodaMonitorAllowedPostStopTailDurationMS;  // +0x888
 long m_nextId;                                          // +0x88C
};
FABLE_STATIC_ASSERT_AT(66, offsetof(CSoundEventManager,EventSetStorage)==0x2c);
FABLE_STATIC_ASSERT_AT(67, offsetof(CSoundEventManager,Resources)==0x7bc);
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
FABLE_STATIC_ASSERT_AT(68, offsetof(CSoundEventManager,m_fader)==0x7d8);
#else
FABLE_STATIC_ASSERT_AT(68, offsetof(CSoundEventManager,FaderStorage)==0x7d8);
#endif
FABLE_STATIC_ASSERT_AT(69, offsetof(CSoundEventManager,ReverbParameters)==0x82c);
FABLE_STATIC_ASSERT_AT(70, offsetof(CSoundEventManager,CodaMonitorAllowedPostStopTailDurationMS)==0x888);
FABLE_STATIC_ASSERT_AT(71, sizeof(CSoundEventManager)==0x890);
#elif defined(FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32) && !defined(FABLE_RETAIL_AMBIENT_EVENT_PASS32)
#include "libpk/CSoundEventStartParams.h"
#elif defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS)
// R-NFB20-2 (b) layout branch (run sndown, rows 0x00C11D00 ctor / 0x00C13470 dtor): the members those two rows construct and destroy,
// at the offsets of the retail stores. The includer also defines FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE (the +0x2C set's QAE ctor / dtor,
// R-NFB21-1), FABLE_RETAIL_CFADER_CTOR_DTOR (the +0x7D8 fader) and, to destroy the +0x7BC resources, FABLE_RETAIL_CAUDIORESOURCES_DTOR.
// Only slot 0 of the 37-slot table 0x012B2748 is declared (later slots: F-NFB20-2); the owner, helper and timer classes are
// forward-declared, each row completes the ones it uses. Descriptive member names (libpk has no PDB or RTTI).
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_TABLE
#include "engine/LHA_CEngine.h"
#include "engine/LHA_CEventPlayOptions.h"
#include "engine/LHA_CBank.h"
namespace LHA { class CEventParamsCallback; class CCaptureOutput; class CET; class CReverbParameters; }
#endif
#include "libpk/CSoundEventSet.h"
#include "libpk/CFader.h"
#include "libpk/CAudioResources.h"
#include "engine/C3DVector.h"
struct CSoundSystem;                                     // the owner (libpk/CSoundSystem.h; nfb22)
struct CSteeringWorldEntry;
struct CStreamCompletionQueue;                                 // +0x7B4 helper: ctor 0x00C26E90, implicit dtor (worker queue +0xC, 0x00C14560)
struct CStreamLoadQueue;                                 // +0x7B8 helper: ctor 0x00C26A30, implicit dtor (worker queue +0xC, 0x00C14630)
class CTimerHost;                                        // +0x7C4: ctor 0x00C25B10 (0x18 bytes), dtor 0x00C25C20
struct CSoundEventManager {                              // vtable 0x012B2748
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_TABLE   // opt-in (kit C_PKTABLES_4): the whole table, as in the branch above
 virtual void SetHeadroomBits(unsigned int);                                          // +0   0x00C10B30
 virtual void SetCodaMonitorAllowedPostStopTailDurationMS(unsigned int);              // +4   0x00C10B00
 virtual void EnableHRTFHemisphereMirroring(bool);                                    // +8   0x00C10A90
 virtual void SetEventParamsCallback(LHA::CEventParamsCallback*);                     // +12  0x00C10C80
 virtual int GetSampleRate();                                                         // +16  0x00C10BA0
 virtual int SetCaptureOutputCallback(LHA::CCaptureOutput*);                          // +20  0x00C10C10
 virtual void SetInterruptBehaviourIncorporatesPriority(bool);                        // +24  0x00C11200
 virtual void SetPlatform2DGain(float);                                               // +28  0x00C11120
 virtual float GetPlatform2DGain();                                                   // +32  0x00C11150
 virtual int SetOutputConfig(LHA::CEngine::EOutputConfigs);                           // +36  0x00C10D40
 virtual LHA::CEngine::EOutputConfigs GetOutputConfig();                              // +40  0x00C10DB0
 virtual int SetRolloffCurve(float);                                                  // +44  0x00C10DD0
 virtual void SetListenerSpatialData(const LHA::CVector&,const LHA::CVector&,const LHA::CVector&); // +48 0x00C10FE0
 virtual void SetListenerPos(const LHA::CVector&);                                    // +52  0x00C110A0
 // VC7.1 lays the overloads of one name out in reverse declaration order, so each group is declared last slot first.
 virtual int PlayEvent(const LHA::CET&,const LHA::CEventPlayOptions&);                // +64  0x00C133D0
 virtual int PlayEvent(LHA::CDriver*,float,const LHA::CEventPlayOptions&);            // +60  0x00C12D50
 virtual int PlayEvent(LHA::CBank&,unsigned int,unsigned int,const LHA::CEventPlayOptions&); // +56 0x00C12E50
 virtual int FindEvent(unsigned int,LHA::CDriver*);                                   // +72  0x00C119D0
 virtual int FindEvent(unsigned int,const LHA::CET&);                                 // +68  0x00C11AC0
 virtual void StopAllEvents();                                                        // +76  0x00C123B0
 virtual void StopEmitterEvents(unsigned int);                                        // +80  0x00C12520
 virtual void StopEventsWithUserData(unsigned int);                                   // +84  0x00C12460
 virtual void EventStop(unsigned int);                                                // +88  0x00C11330
 virtual void EventRelease(unsigned int);                                             // +92  0x00C114B0
 virtual void EventSetPan(unsigned int,float);                                        // +96  0x00C115D0
 virtual void EventSetGain(unsigned int,float);                                       // +100 0x00C113B0
 virtual void EventSetPitch(unsigned int,float);                                      // +104 0x00C11430
 virtual void EventSet3DPos(unsigned int,const LHA::CVector&);                        // +108 0x00C11520
 virtual float EventGetPosition(unsigned int,int&);                                   // +112 0x00C11650
 virtual int EventGetState(unsigned int);                                             // +116 0x00C11C00
 virtual unsigned int GetWaitingEventCount();                                         // +120 0x00C125E0
 virtual unsigned int GetPlayingEventCount();                                         // +124 0x00C12680
 virtual void SetReverbTailWaitTimeMS(float);                                         // +128 0x00C11710
 virtual void SetReverbFadeUpTimeMS(float);                                           // +132 0x00C11780
 virtual void SetReverbFadeDownTimeMS(float);                                         // +136 0x00C117F0
 virtual bool SetReverbParameters(const LHA::CReverbParameters&);                     // +140 0x00C11860
 virtual void SetReverbLevel(float,float);                                            // +144 0x00C118E0
#else
 virtual void SetHeadroomBits(unsigned int);             // slot 0 (0x00C10B30), LHA::CEngine slot 0 (R-NFB20-1)
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_UPDATEPLAYBACKS
 void UpdatePlaybacks();                                              // 0x00C11F50 (row 0x00C1C110)
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_TABLE
 CSoundEventManager(CSoundSystem*,long,long,long,float,float,CSteeringWorldEntry*);      // 0x00C11D00: the three sizes of the event set are whole numbers (0x00C222D0)
#else
 CSoundEventManager(CSoundSystem*,float,float,float,float,float,CSteeringWorldEntry*);   // 0x00C11D00
#endif
 ~CSoundEventManager();                                  // 0x00C13470 (not virtual, R-NFB17-1)
 void Shutdown();                                        // 0x00C123B0 (landed spelling; table slot 19)
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
 void Update();                                          // 0x00C12880
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK
 void ReleaseBank(class CStreamSoundBank* bank);         // 0x00C12140
#endif
 CSoundSystem* Owner;                                    // +0x004 (rate float at its +0x70)
 C3DVector ListenerPosition;                             // +0x008 (0,0,0)
 C3DVector ListenerFront;                                // +0x014 (0,1,0)
 C3DVector ListenerTop;                                  // +0x020 (0,0,1)
 CSoundEventSet m_events;                                // +0x02C
 unsigned char Unrecovered7b0[4];                        // +0x7B0 (not stored by the ctor)
 CStreamCompletionQueue* HelperA;                              // +0x7B4
 CStreamLoadQueue* HelperB;                              // +0x7B8
 CAudioResources* Resources;                             // +0x7BC, constructed in 00C11D00
 float Gain;                                             // +0x7C0 (1.0)
 CTimerHost* Timer;                                      // +0x7C4 (50 Hz, the resources as its target)
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_CHANGE_BITS   // opt-in (kit C_PKTABLES_7): the bits of the word that Update 0x00C12880 passes on, and the two functions that set one of them. Descriptive names.
 unsigned long PitchChanged : 1;                         // +0x7C8 bit 0
 unsigned long GainChanged : 1;                          // bit 1
 unsigned long RolloffChanged : 1;                       // bit 2 (SetRolloffCurve 0x00C10DD0 sets it with bit 1)
 void MarkPitchChanged();                                // 0x00C111C0
 void MarkGainChanged();                                 // 0x00C11180
#else
 long Member7c8;                                         // +0x7C8
#endif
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
#include "libpk/PKCEventTriggers.h"   // PKCEventTriggers::Find 0x00C196A0, CNamedEntry, CSoundDriverList
struct CSoundSystem {
    unsigned char Unrecovered00[0x68];
    PKCEventTriggers* EventMap;                   // +0x68
};
//
//
//
#endif
struct CDriver;
struct CSoundEvent;
#else
#ifdef FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
struct CSoundEvent;
#else
class CSoundEvent;
#endif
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
 long PlaySoundList(CNamedEntry*,const LHA::CEventPlayOptions&);
 long PlaySoundList(CNamedEntry*,const CPKVoiceParams*);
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
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES   // opt-in (kit C_PKTABLES_4): the names of LHA::CEngine for the slots whose rows still had others
 virtual void StopEmitterEvents(unsigned int);              // slot 20, 0x00C12520
 virtual void StopEventsWithUserData(unsigned int);         // slot 21, 0x00C12460
#else
 virtual void StopEventsWithField24(void*); // C12520, pointer identity filter.
 virtual void StopEventsWithField10(void*); // C12460, pointer identity filter.
#endif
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
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES
 virtual void EventSet3DPos(unsigned int,const LHA::CVector&); // slot 27, 0x00C11520
 virtual float EventGetPosition(unsigned int,int&);         // slot 28, 0x00C11650
 virtual int EventGetState(unsigned int);                   // slot 29, 0x00C11C00
 virtual unsigned int GetWaitingEventCount();               // slot 30, 0x00C125E0
 virtual unsigned int GetPlayingEventCount();               // slot 31, 0x00C12680
#else
 virtual void SetEventPosition(long,const C3DVector&); // C11520 forwards slots8 and5.
#endif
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
#if defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES) && defined(FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL)
 unsigned long GetNumEvents() { return m_events.Events.m_count; }
 CSoundEvent* GetEvent(unsigned long index) { return m_events.Events.Get(index); }
#endif
#if defined(FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES)
 unsigned char Unrecovered7b0[8];
 long StreamOwner;
 CAudioResources* Resources;                            // +7BC, constructed in 00C11D00
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
 float Gain;                                            // +7C0
 unsigned char Unrecovered7c4[4];
 unsigned long Member7c8;                               // +7C8, the changes that Update hands to every event
 unsigned char Unrecovered7cc[4];
 float FadeInTime, FadeOutTime;                         // +7D0, +7D4: in ms; CPhysicalPlayer::Play 0x00C271F0 makes the attack and the release of the level envelope of them
 unsigned char Unrecovered7d8[0xAD];
#else
 unsigned char Unrecovered7c0[0xC5];
#endif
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
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES     // opt-in, declarations only: the walks over the event pool that every frame makes
 void Update();                                                       // 0x00C12880
 void UpdateItems();                                                  // 0x00C11CB0
 void TraceEvents();                                                  // 0x00C12720
 void DetachBuffer(struct CStreamBuffer* buffer);                     // 0x00C12270
 void GetEventStatistics(struct CSoundEventStats* stats);             // 0x00C12300
 void AssignPendingItems();                                           // 0x00C10CD0
 void UpdateReverb();                                                 // 0x00C12040
#endif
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
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK
 void ReleaseBank(CStreamSoundBank*);                                 // 0x00C12140 (NE3, 2026-12-22; descriptive, declaration only)
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_UPDATEPLAYBACKS
 // NF63 (round 7, row 0x00C11F50): the playback-slot walk (called by 0x00C1C110) and the pending-item pass it ends with (catalog
 // CSoundEventManager::AssignPendingItems 0x00C10CD0; also called by the landed 0x00C11330 / 0x00C12880). Descriptive names (libpk has
 // no PDB). Declarations only.
 void UpdatePlaybacks();                                              // 0x00C11F50
 void AssignPendingItems();                                           // 0x00C10CD0
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
 void UpdatePlaybackReverbLevels();                                   // 0x00C12000 (EVENT_UPDATE_1; descriptive, declaration only)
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
