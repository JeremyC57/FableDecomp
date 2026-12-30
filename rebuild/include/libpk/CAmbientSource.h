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
#ifdef FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME             // opt-in (kit C_PKTABLES_3, row 0x00C37990): constructor, destructor and the lists with their classes
#include "libpk/CAmbientTriggerLists.h"
class CSoundEmitter;                                    // the object that CAmbientOwnerView shows a part of (libpk/CSoundEmitter.h)
#endif
class CAmbientSource {
public:
#ifdef FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
    CAmbientSource(CSoundEmitter* owner, void* definition);   // 0x00C47340
    ~CAmbientSource();                                  // 0x00C473F0
    void CreateTriggers();                              // 0x00C47050
    void CreateChannels();                              // 0x00C470E0
    void ClearTriggers();                               // 0x00C47170
    void ClearChannels();                               // 0x00C471C0
    CSoundEmitter* m_pOwner;                            // +0x00
#else
    CAmbientOwnerView* m_pOwner;                        // +0x00
#endif
    void*              m_pDefinition;                   // +0x04
#ifdef FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
    CAmbientTriggerList m_triggers;                     // +0x08
    CAmbientChannelList m_channels;                     // +0x38
#else
    CDueListView       m_triggers;                      // +0x08 waiting triggers (CAmbientTrigger)
#endif
    float GetVolume();                                  // 0x00C46F40
#ifdef FABLE_RETAIL_CAMBIENTSOURCE_UPDATE_ONE
    void Update();                                      // opt-in (row 0x00C37970): 0x00C47300. Declaration only.
#endif
#ifdef FABLE_RETAIL_CAMBIENTSOURCE_LIST_KEY
    void* const& GetDefinition() const { return m_pDefinition; }        // opt-in: the key of CAmbientSourceList (libpk/CAmbientSourceList.h)
#endif
};
#endif // FABLE_LIBPK_CAMBIENTSOURCE_H
