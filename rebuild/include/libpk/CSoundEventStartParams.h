#ifndef FABLE_LIBPK_CSOUNDEVENTSTARTPARAMS_H
#define FABLE_LIBPK_CSOUNDEVENTSTARTPARAMS_H
#include "libpk/CPKVoiceParams.h"
// The record layout is read by CSoundEventManager::StartEvent and CSoundEvent::Initialise.
struct SPKPlaybackRequest {                                 // 0x28 bytes
    unsigned long Is3D;                                // +0x00
    CSoundPosition Position;                                 // +0x04
    float         MinDistance;                                 // +0x14
    float         MaxDistance;                                  // +0x18
    float Pan;                                  // +0x1c
#ifdef FABLE_RETAIL_SOUND_EVENT_LEVELS_PASS33
    float FadeEnd;                                          // +0x20
#else
    unsigned long m_userData;                               // +0x20
#endif
    unsigned long m_callback;                               // +0x24
    SPKPlaybackRequest();                                   // 0x00C108A0
};

#ifndef FABLE_RETAIL_SOUND_EVENT_LEVELS_PASS33
struct SVoiceLevels {                                       // 0x14 bytes
    float          Gain;
    float          VoiceGain;
    float          Pitch;
    float          VoicePitch;
    unsigned short GainSendFaders;
    unsigned short PitchSendFaders;
    SVoiceLevels() : Gain(1.0f), VoiceGain(1.0f), Pitch(1.0f), VoicePitch(1.0f), GainSendFaders(0), PitchSendFaders(0) {}
};
#endif

struct SEventKey {
    long m_flags;
    long m_delay;
};

struct CDriver;
struct CSample;
#ifdef FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
#include "libpk/CSoundEventSet.h"
#endif
struct CSoundEventManager;
#ifndef FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
struct CSoundEvent {
#ifdef FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
    void Stop(CSoundEventManager*);
#endif
    long IsActive() const;                                  // 0x00C20840
    void Initialise(CSoundEventManager* manager, long id, long delay, long priority, CSample* sample, CDriver* driver,
                    long category, long loopCount, long looped, const SPKPlaybackRequest* request, const SEventKey* key,
                    const SVoiceLevels* levels, bool track0, bool track1, bool track2, bool streamed);   // 0x00C21C20
};

struct CSoundEventManager {
#ifdef FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
    unsigned char Unrecovered00[0x2c];
    CSoundEventSet m_events;
    unsigned char UnrecoveredAfterEvents[0x88c-0x2c-sizeof(CSoundEventSet)];
    void UpdateItems();
#else
    unsigned char Unrecovered00[0x88c];
#endif
    CSoundEvent* StartEvent(CDriver*, long flags, const CPKVoiceParams*, long* eventId);
    long          m_nextId;                                 // +0x88c
#ifdef FABLE_RETAIL_LIBPK_EXISTING_EVENT_PASS33
    // Same interface as CSoundEventManager.h at 00C11230 and CSampleRef::Bind.
    int CheckExisting(class CSoundSample* sample, long driverKey, long group, long emitter,
                      long interruptable, unsigned long priority);
#else
    long CheckExisting(CSample* sample, CDriver* driver, long category, long loopCount, long looped, long priority);   // 0x00C11230
#endif
    CSoundEvent* AcquireEvent(unsigned long priority);      // 0x00C11F00
    CSoundEvent* StartEvent(CSample* sample, const CSoundPlayParameters* source, long flags, CDriver* driver,
                            const CPKVoiceParams* voice, long* eventId);
};
#endif

#endif
