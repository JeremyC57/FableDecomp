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
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventSet.h"
#if defined(FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23) || defined(FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23)
#include "engine/C3DVector.h"
#endif
#include "libpk/CStreamSoundBank.h"
#include "engine/LHA_CEngine.h"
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
struct CDriver;
struct CSoundEvent;
#else
class CSoundEvent;
#endif
// First15native virtual entries012B2748..012B2780; later unused entries omitted.
// Slots +08 and +24 match the LHA::CEngine interface in both original PDBs.
struct CSoundEventManager {
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS
 // R-NFB20-1 opt-in (run nfb20, row 0x00C10B30): slot 0 is LHA::CEngine::SetHeadroomBits(unsigned int), vftable offset 0 in Ego_r
 // TPI 0x62cc0 and FableWin TPI 0x70bec; retail CSoundManagerLH::SetHeadroomBits 0x00A3E330 reaches it through CSystem::GetEngine.
 virtual void SetHeadroomBits(unsigned int);                          // 0x00C10B30
#else
 virtual void AddToWorld(void*);
#endif
 virtual void SetMember888(long);
 virtual void EnableHRTFHemisphereMirroring(bool);
 virtual void SetMember7cc(long);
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
 virtual void SetEventGain(long,float); // C113B0 forwards event slot2.
 virtual void SetEventPlaybackParameter(long,float); // C11430 forwards event slot3.
 virtual void SetEventPosition(long,const C3DVector&); // C11520 forwards slots8 and5.
#endif
#if defined(FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23) || defined(FABLE_RETAIL_STREAMED_TYPED_MANAGER_PASS23)
 unsigned char Unrecovered04[4];
 C3DVector ListenerPosition,ListenerFront,ListenerTop;
#else
 unsigned char Unrecovered04[0x28];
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
 unsigned char Unrecovered7bc[0xd0];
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
#endif
