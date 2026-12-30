#ifndef FABLE_LIBPK_CSOUNDEVENTGROUP_H
#define FABLE_LIBPK_CSOUNDEVENTGROUP_H
#include "rebuild_abi.h"
#include <stddef.h>
#ifdef FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#include "libpk/CSoundPosition.h"
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#include "libpk/CSampleRef.h"
#include "libpk/CSoundPosition.h"
#include "libpk/CVirtualPlayer.h"
struct CPhysicalPlayer;
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#ifdef FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
struct CSoundEvent;
#else
class CSoundEvent;
#endif
class CString;
struct SPlayDesc {
    long Mode;
    CSoundPosition Position;
    float Range[2];
    float Pan;
    float Minimum, Maximum;
    SPlayDesc() : Mode(0), Position(), Minimum(0.0f), Maximum(0.0f) {}
};
#ifdef FABLE_RETAIL_STATE_OWNER_PASS33
struct CPhysicalPlayer : CEventPlayer {
#else
struct CPhysicalPlayer {
#endif
    void Play(CSoundEventManager*,SPlayDesc*,CSoundEvent*,SSamplePlaybackPosition*,float,float);
#ifdef FABLE_RETAIL_CPHYSICALPLAYER_UPDATEMANAGERTIME
    void UpdateManagerTime(CSoundEventManager* manager);   // 0x00C271E0 (opt-in, row 0x00C27540; declaration only)
#endif
#ifdef FABLE_RETAIL_CPHYSICALPLAYER_LAYOUT                 // opt-in (row 0x00C271F0): the members that Play fills; libpk/CCodaPlayback.h has the same object under its other name
    CSoundEvent*  m_pEvent;                                // +0x04
    void*         m_pSample;                               // +0x08 the CODA sample
    void*         m_pSource;                               // +0x0C the CODA source
    long          m_loopsLeft;                             // +0x10
    unsigned long m_loopPoint;                             // +0x14
    long          m_bArmed;                                // +0x18
    unsigned long m_priority;                              // +0x1C
    unsigned long m_length;                                // +0x20
    bool          m_bLooping;                              // +0x24
    bool          m_b3D;                                   // +0x25
    bool          m_bStarted;                              // +0x26
    bool          m_bEndTimerRunning;                      // +0x27
    bool IsLooping() const { return m_loopsLeft != 0; }
#endif
};
#endif
struct CSoundChannel;
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#include "libpk/CSoundEventStartParams.h"
#endif
#endif
struct CSoundEventManager;
class CSoundEventGroup;
#ifdef FABLE_RETAIL_STATE_OWNER_PASS33
struct CSoundEventStats {
    long WaitingForPlayer, WaitingForData, WaitingForMemory;
    long Physical, Virtual, Total;
};
#endif
// Descriptive audio-library identities: original names absent from all three PDBs.
// Native C20390 / C345B0: three coordinate words and a byte flag, sizeof16.
// Only used by the proven virtual prefix; no new implementation is supplied.
struct CSoundPosition;
#ifdef FABLE_RETAIL_CSOUNDEVENTGROUP
// Layout: native C21BA0 table012B3674; C23A1E array stride0xB4.
// The first nine virtual slots are declared; later unused slots are not modeled.
#if defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT) || defined(FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG)   // STRUCT_TAG: the tag alone, for the event pool and the event lists
struct CSoundEvent {                 // P50STREAM opt-in: struct key (see CSoundEventList.h)
#else
class CSoundEvent {
#endif
public:
#if defined(FABLE_RETAIL_LIBPK_LIST_KEYS) && defined(FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32)   // the keys of the event lists (libpk/CSoundEventLists.h)
    const unsigned long& GetPriority() const { return Priority; }
    CSoundSample* const& GetSample() const { return Sample.Sample; }
    const CSampleRef& GetSampleRef() const { return Sample; }
#endif
    virtual long* GetIndexSlot();
    virtual void EventStop(CSoundEventManager* manager);
    virtual void SetUserGain(CSoundEventManager* manager,float gain);
    virtual void SetUserPitch(CSoundEventManager* manager,float value);
    virtual void EventRelease(CSoundEventManager* manager);
    virtual void Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position);
    virtual void SetPositionParameters(CSoundEventManager* manager,float first,float second);
    virtual void ApplyPan(CSoundEventManager* manager,float pan);
    virtual bool GetPositionFlag(CSoundEventManager* manager);
#ifdef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
    virtual float GetPosition(CSoundEventManager* manager, long* remaining);
    virtual long GetPlaybackKind(CSoundEventManager* manager);
    virtual bool QueryPlaying(CSoundEventManager* manager);
    CSoundEvent();
    ~CSoundEvent();
    void CheckState(long expected);
#ifdef FABLE_RETAIL_CSOUNDEVENT_EVENT_PASSES               // opt-in, declarations only: what the manager's walks over its pool call
    long IsActive() const;                                              // 0x00C20840
    class CString Describe(CSoundEventManager* manager);                // 0x00C21040
#endif
#ifdef FABLE_RETAIL_EVENT_RESUME_PASS33
    void StopWaitingForData(CSoundEventManager*);
    void ResumeAfterData(CSoundEventManager*);
#endif
    long GetMode();
#ifdef FABLE_RETAIL_STATE_OWNER_PASS33
    CEventPlayer* GetActivePlayer();
    void GetPlaybackPosition(CSoundEventManager*,SSamplePlaybackPosition*);
    void Update(CSoundEventManager*,unsigned long);
    long IsWaitingOrPlayingPhysical();
    void ReturnToIdle(CSoundEventManager*);
    void Restart(CSoundEventManager*);
    long IsWaiting();
    void CountInto(CSoundEventStats*);
    void YieldPhysicalPlayer(CSoundEventManager*);
    void AssignPhysicalPlayer(CSoundEventManager*, CPhysicalPlayer*);
    struct CStreamBuffer* StopPhysical(CSoundEventManager*);
    long IsPlayingPhysical();
    long IsVirtualPlayback();
    void StopPlayback(CSoundEventManager*);
    bool IsPlaying(CSoundEventManager*);                                // 0x00C20C10 (window row; vftable slot 11 0x00C20FE0 forwards to it)
    void StopListening(CSoundEventManager*);
    void SetPriority(CSoundEventManager*,long);
    void SetPositionParameters(float,float);
#endif
    void SetUserPitch(float pitch);
    void SetUserGain(float gain);
    void Set3DPosition(const CSoundPosition& position);
    void Set2DPosition(float pan);
    void UpdateTrackedParameters(CSoundEventManager* manager);
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
    void Play(CSoundEventManager*);
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    void Stop(CSoundEventManager*);
    void WaitForData(CSoundEventManager*);
    void WaitForMemory(CSoundEventManager*);
    void WaitForPhysicalPlayer(CSoundEventManager*,struct CStreamBuffer*);
    void PlayPhysical(CSoundEventManager*,CStreamBuffer*,CPhysicalPlayer*);
#ifdef FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
    void StopWaitingForMemory(CSoundEventManager*);
    CStreamBuffer* StopWaitingForPhysicalPlayer(CSoundEventManager*);
    long RetryAfterMemory(CSoundEventManager*);
#endif
#endif
    void PlayVirtual(CSoundEventManager*);
    long HasPositiveGain(CSoundEventManager*);
    long IsPlayingVirtual();
    void Initialise(CSoundEventManager*, long, long, long, CSample*, CDriver*, long, long, long,
                    const SPKPlaybackRequest*, const SEventKey*, const SVoiceLevels*, bool, bool, bool, bool);
#endif
#endif
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    SSamplePlaybackPosition Playback;
#else
    SEventKey Key;
#endif
#else
    unsigned char UnrecoveredState04[8];
#endif
    long Index;
#ifdef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
    unsigned char UnrecoveredState10[4];
    unsigned long Priority;
    CSampleRef Sample;
    unsigned long Pending;
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
    bool Streamed;
    unsigned char UnrecoveredState2d[3];
#else
    unsigned char UnrecoveredState2c[4];
#endif
#elif defined(FABLE_RETAIL_CSOUNDEVENTMANAGER_CHECK_EXISTING_PASS23)
#ifdef FABLE_RETAIL_CSOUNDEVENT_KEYFIELDS
    // NF63 (round 7, row 0x00C120A0): the pointer-identity keys the manager's stop filters compare (+0x10 by StopEventsWithField10
    // 0x00C12460, +0x18 by 0x00C120A0, +0x24 by StopEventsWithField24 0x00C12520); descriptive names in the header's Field<offset>
    // spelling (libpk has no PDB). Same layout as the default branch.
    void* Field10;
    unsigned long Priority;
    void* Field18;
    unsigned char UnrecoveredState1c[8];
    void* Field24;
    long Pending;
#else
    unsigned char UnrecoveredState10[4];
    unsigned long Priority;
    unsigned char UnrecoveredState18[16];
    long Pending;
#endif
    unsigned char UnrecoveredState2c[4];
#ifdef FABLE_RETAIL_CSOUNDEVENT_ISACTIVE
    // NF63 (round 7): the state test at 0x00C20840 (state word +0xAC != 0), landed as ?IsActive@CSoundEvent@@QBEJXZ (0x00C123B0 binds it).
#ifdef FABLE_RETAIL_CSOUNDEVENT_STATE_TESTS         // opt-in (kit C_PKTABLES_4): the four tests of the state word, IsActive const as its row has it
    long IsActive() const;                                              // 0x00C20840
    long IsWaiting();                                                   // 0x00C20EF0 (states 2 to 4)
    long IsPlayingPhysical();                                           // 0x00C20F20 (state 6)
    long IsVirtualPlayback();                                           // 0x00C20F40 (state 5)
#else
    long IsActive() const;                                              // 0x00C20840
#endif
#endif
    bool IsPlaying(CSoundEventManager*);
    void Stop(CSoundEventManager*);
    void StopPlayback(CSoundEventManager*);
#else
    unsigned char UnrecoveredState10[32];
#endif
    CSoundEventGroup* Group;
    CSoundEvent* Next;
#ifdef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
    CQuadHolder PositionHolder;
    CVirtualPlayer VirtualPlayer;
    CPhysicalPlayer* PhysicalPlayer;
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    CStreamBuffer* Channel;
#else
    CSoundChannel* Channel;
#endif
    unsigned long Dirty;
    unsigned short State, TrackFlags;
#ifdef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
    bool Active;
    unsigned char UnrecoveredStateb1[3];
#else
    unsigned char UnrecoveredStateb0[4];
#endif
#elif defined(FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23)
    CQuadHolder PositionHolder;
    void* PPlayingData;
    unsigned char UnrecoveredState4c[0x68];
#else
    unsigned char UnrecoveredState38[124];
#endif
};
#ifdef FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
FABLE_STATIC_ASSERT_AT(101, offsetof(CSoundEvent, Sample) == 0x18);
FABLE_STATIC_ASSERT_AT(102, offsetof(CSoundEvent, PositionHolder) == 0x38);
FABLE_STATIC_ASSERT_AT(103, offsetof(CSoundEvent, VirtualPlayer) == 0x78);
FABLE_STATIC_ASSERT_AT(104, offsetof(CSoundEvent, TrackFlags) == 0xAE);
#endif
// Layout: C240BF array stride12; ctorC29F50 vptr0, Index4=-1, First8=null.
// Slots012B40A4..012B40C4 correspond exactly to the concrete event prefix.
class CSoundEventGroup {
public:
#ifdef FABLE_RETAIL_STATE_OWNER_PASS33
    void RemoveEvent(CSoundEventManager*, CSoundEvent*);
#endif
#ifdef FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
    void Initialise(CSoundEventManager*,long,CSoundEvent*);
    void AddMember(CSoundEvent*);
#endif
    virtual long* GetIndexSlot();
    virtual void EventStop(CSoundEventManager* manager);
    virtual void SetUserGain(CSoundEventManager* manager,float gain);
    virtual void SetUserPitch(CSoundEventManager* manager,float value);
    virtual void EventRelease(CSoundEventManager* manager);
    virtual void Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position);
    virtual void SetPositionParameters(CSoundEventManager* manager,float first,float second);
    virtual void ApplyPan(CSoundEventManager* manager,float pan);
    virtual bool GetPositionFlag(CSoundEventManager* manager);
#ifdef FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
    // Slots 9 and 10 dispatch to the first member. Slot 11 visits Next
    // until one member reports true or the chain ends.
    virtual float GetPosition(CSoundEventManager* manager, long* remaining);
    virtual long GetPlaybackKind(CSoundEventManager* manager);
    virtual bool QueryPlaying(CSoundEventManager* manager);
    CSoundEventGroup();
    ~CSoundEventGroup();
#endif
    long Index;
    CSoundEvent* First;
};
FABLE_STATIC_ASSERT_AT(48, sizeof(CSoundEvent)==0xB4);
FABLE_STATIC_ASSERT_AT(49, offsetof(CSoundEvent,Index)==0x0C);
FABLE_STATIC_ASSERT_AT(50, offsetof(CSoundEvent,Group)==0x30);
FABLE_STATIC_ASSERT_AT(51, offsetof(CSoundEvent,Next)==0x34);
FABLE_STATIC_ASSERT_AT(52, sizeof(CSoundEventGroup)==12);
FABLE_STATIC_ASSERT_AT(53, offsetof(CSoundEventGroup,Index)==4);
FABLE_STATIC_ASSERT_AT(54, offsetof(CSoundEventGroup,First)==8);
#endif
#endif
