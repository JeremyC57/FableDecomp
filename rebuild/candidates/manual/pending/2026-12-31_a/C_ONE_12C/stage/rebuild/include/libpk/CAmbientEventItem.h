#ifndef FABLE_LIBPK_CAMBIENTEVENTITEM_H
#define FABLE_LIBPK_CAMBIENTEVENTITEM_H
// One waiting or playing sound of an ambient emitter (0x10 bytes). Cut out of libpk/CAmbientEvent.h, which includes it at the same place, so that the list of the events
// (libpk/CAmbientEventList.h) can stand before the emitter that holds it.
#ifndef FABLE_LIBPK_CAMBIENTEVENT_H      // libpk/CAmbientEvent.h has declared them
class CAmbientEmitter;
struct CGridListenerLink;
struct CSoundEventManager;
#endif
class CPKVoiceHandle {
public:
#ifdef FABLE_RETAIL_CPKVOICEHANDLE_DTOR          // opt-in (row 0x00C45030): out of line in Fable.exe, 0x00C61C90. Declaration only.
    ~CPKVoiceHandle();
#endif
#ifdef FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
    void* SoundDefinition;
    unsigned long DueTime;
    bool Random;
    long Handle;
    void UpdateScaledParameter(CAmbientEmitter*);
#endif
    CGridListenerLink* GetContext(CAmbientEmitter* emitter);
    CSoundEventManager* GetEventManager(CAmbientEmitter* emitter);
};
class CAmbientEvent : public CPKVoiceHandle {
public:
#ifndef FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
    void* SoundDefinition;
    unsigned long DueTime;
    bool Random;
    long Handle;
#endif
#ifdef FABLE_RETAIL_CAMBIENTEVENT_LIST_KEY       // opt-in: the key of CAmbientEventList (libpk/CAmbientEventList.h)
    const unsigned long& GetDueTime() const { return DueTime; }
#endif
    CAmbientEvent(void* definition, bool random);
    void Trigger(CAmbientEmitter* emitter);
#ifdef FABLE_RETAIL_AMBIENT_EVENT_RESCHEDULE
    void Reschedule(CAmbientEmitter* emitter);       // 00C61CA0
#endif
};
#endif // FABLE_LIBPK_CAMBIENTEVENTITEM_H
