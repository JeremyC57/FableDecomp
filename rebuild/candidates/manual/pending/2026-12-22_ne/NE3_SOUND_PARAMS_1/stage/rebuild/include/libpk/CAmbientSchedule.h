#ifndef FABLE_LIBPK_CAMBIENTSCHEDULE_H
#define FABLE_LIBPK_CAMBIENTSCHEDULE_H
// What CAmbientEvent::Reschedule 0x00C61CA0 and CAmbientTrigger::Schedule 0x00C62400 use of the sound bank and of their lists. DESCRIPTIVE
// (libpk has no PDB; no RTTI on these objects).
struct CEmitterDelay {                                  // landed name of 0x00C2D100's class
    long  m_base;                                       // +0x00
    float m_period;                                     // +0x04
    long PickDelay(float rate);                         // 0x00C2D100
};
struct CBankDelayView {                                 // the sound bank behind CGridListenerLink (libpk/CGridCursor.h)
    unsigned char Unrecovered00[0x70];
    CEmitterDelay m_delay;                              // +0x70
};
struct CDueListView {                                   // a typed list of waiting items (libpk/PKCTRList.h): slot 9 adds one
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008();
    virtual void Add(void* item);                       // slot 9 (+0x24)
};
#endif // FABLE_LIBPK_CAMBIENTSCHEDULE_H
