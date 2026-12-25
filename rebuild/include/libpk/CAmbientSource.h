#ifndef FABLE_LIBPK_CAMBIENTSOURCE_H
#define FABLE_LIBPK_CAMBIENTSOURCE_H
// The first members of an ambient source, as the landed rows CAmbientSource::ProcessTriggers 0x00C46F90 and CAmbientTrigger::Play 0x00C62530 use them.
// DESCRIPTIVE (libpk has no PDB; no RTTI).
#include "libpk/CAmbientSchedule.h"
struct CGridListenerLink;
struct CAmbientOwnerView {                              // the set that owns the source
    unsigned long       Unrecovered00;                  // +0x00
    CGridListenerLink** m_ppBank;                       // +0x04 the object whose first word is the sound bank
    unsigned long       Unrecovered08;                  // +0x08
    long                m_emitterId;                    // +0x0C passed on as the voice's emitter
    unsigned long       Unrecovered10;                  // +0x10
    float               m_position[3];                  // +0x14
};
class CAmbientSource {
public:
    CAmbientOwnerView* m_pOwner;                        // +0x00
    void*              m_pDefinition;                   // +0x04
    CDueListView       m_triggers;                      // +0x08 waiting triggers (CAmbientTrigger)
    float GetVolume();                                  // 0x00C46F40
#ifdef FABLE_RETAIL_CAMBIENTSOURCE_LIST_KEY
    void* const& GetDefinition() const { return m_pDefinition; }        // opt-in: the key of CAmbientSourceList (libpk/CAmbientSourceList.h)
#endif
};
#endif // FABLE_LIBPK_CAMBIENTSOURCE_H
