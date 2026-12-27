#ifndef FABLE_LIBPK_CSOUNDCONTROL_H
#define FABLE_LIBPK_CSOUNDCONTROL_H
// What the sound event manager can do with a playing sound, whatever it is made of: one event, a group of events (libpk/CSoundEventGroup.h) or an emitter
// (libpk/CSoundEmitter.h). Descriptive names (libpk has no PDB or RTTI). The twelve functions and their order are those of the tables 0x012B3674 (event), 0x012B40A4
// (group) and 0x012B5370 (emitter); their names are the landed ones of the event and the group. Fable.exe has no table of this class, so it is novtable.
struct CSoundEventManager;
struct CSoundPosition;
class __declspec(novtable) CSoundControl {
public:
    virtual const unsigned long& GetIndexSlot() const = 0;                                                   // slot 0: the key of the list (comparators 0x00C24E70 to 0x00C24EE0)
    virtual void EventStop(CSoundEventManager* manager) = 0;                                                 // slot 1
    virtual void SetUserGain(CSoundEventManager* manager, float gain) = 0;                                   // slot 2
    virtual void SetUserPitch(CSoundEventManager* manager, float pitch) = 0;                                 // slot 3
    virtual void EventRelease(CSoundEventManager* manager) = 0;                                              // slot 4
    virtual void Set3DPosition(CSoundEventManager* manager, const CSoundPosition& position) = 0;             // slot 5
    virtual void SetPositionParameters(CSoundEventManager* manager, float first, float second) = 0;          // slot 6
    virtual void ApplyPan(CSoundEventManager* manager, float pan) = 0;                                       // slot 7
    virtual bool GetPositionFlag(CSoundEventManager* manager) = 0;                                           // slot 8
    virtual float GetPosition(CSoundEventManager* manager, long* remaining) = 0;                             // slot 9
    virtual long GetPlaybackKind(CSoundEventManager* manager) = 0;                                           // slot 10
    virtual bool QueryPlaying(CSoundEventManager* manager) = 0;                                              // slot 11
};
#endif // FABLE_LIBPK_CSOUNDCONTROL_H
