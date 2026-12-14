#ifndef FABLE_LIBPK_CVIRTUALPLAYER_H
#define FABLE_LIBPK_CVIRTUALPLAYER_H
#include "rebuild_abi.h"
#include <stddef.h>

struct CSoundEventManager;
struct CSoundPosition;
struct SSamplePlaybackPosition {
    float Fraction;
    long LoopsRemaining;
};

// The virtual player inside an event is selected in playback states 3, 4 and 5.
// The corresponding physical player is selected in state 6. These names are descriptive.
#ifdef FABLE_RETAIL_STATE_OWNER_PASS33
// Descriptive common prefix of physical and virtual players from 00C20750.
struct CEventPlayer {
    virtual void SetPitch(float) = 0;
    virtual void SetGain(CSoundEventManager*,float) = 0;
    virtual void GetPosition(CSoundEventManager*,SSamplePlaybackPosition*) = 0;
    virtual void Release() = 0;
    virtual void Update() = 0;
    virtual void Finish() = 0;
    virtual void SetDistance(float) = 0;
    virtual void SetRecord(CSoundPosition*) = 0;
};
struct CVirtualPlayer : CEventPlayer {
#else
struct CVirtualPlayer {
#endif
#ifdef FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
    void Start(struct CSample*, SSamplePlaybackPosition*, float);
#endif
    virtual void SetPitch(float pitch);
    virtual void SetGain(CSoundEventManager* manager, float gain);
    virtual void GetPosition(CSoundEventManager* manager, SSamplePlaybackPosition* position);
    virtual void Release();
    virtual void Update();
    virtual void Finish();
    virtual void SetDistance(float distance);
    virtual void SetRecord(CSoundPosition* position);

    enum PlaybackPhase { Intro, Loop, Tail, Finished };
    float BaseRate;
    long LoopsRemaining;
    unsigned long Position;
    unsigned long Phase;
    unsigned long IntroLength;
    unsigned long LoopLength;
    unsigned long TailLength;
    unsigned long LastTick;
    float PlaybackRate;
};
FABLE_STATIC_ASSERT_AT(1, sizeof(CVirtualPlayer) == 0x28);
FABLE_STATIC_ASSERT_AT(2, offsetof(CVirtualPlayer, Position) == 0x0C);
FABLE_STATIC_ASSERT_AT(3, offsetof(CVirtualPlayer, LastTick) == 0x20);
#endif
