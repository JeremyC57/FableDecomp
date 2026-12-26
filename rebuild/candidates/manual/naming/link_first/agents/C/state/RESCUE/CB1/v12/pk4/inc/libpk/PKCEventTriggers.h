#ifndef FABLE_LIBPK_PKCEVENTTRIGGERS_H
#define FABLE_LIBPK_PKCEVENTTRIGGERS_H
// PKCEventTriggers: libpk's implementation of LHA::CEventTriggers, 8 bytes, class table 0x012B2F98 with eight slots. The names, the order and the prototypes of
// the slots are those of the interface (FableWin.pdb and Ego_r.pdb, engine/LHA_CEventTriggers.h); LHA::CSystem hands the object out (0x00C09682 builds it).
// Descriptive names (libpk has no PDB or RTTI): the class, after the interface; GetScope and Find, as the landed rows had them under the older class name
// CObjectMap; the three functions that answer a query for an event that is found already are named after the slot that calls them.
#include "engine/LHA_CEventTriggers.h"
struct CDriver;                                     // libpk/CCustomDriver.h
struct CItemDispatcher;                             // libpk/CItemList.h: the named items of a bank, or of the system
#ifdef FABLE_RETAIL_PKCEVENTTRIGGERS_DEFAULT_SCOPE   // opt-in (row 0x00C196A0): the part of the owner that GetScope reads
struct CSoundSystem {
    unsigned char Unrecovered00[0x3c];
    unsigned char m_defaultSet[4];                                      // +0x3C a CItemDispatcher (0x00C094F9)
};
#else
struct CSoundSystem;                                // libpk/CSoundSystemOwner.h
#endif

struct CSoundDriverList {                           // the drivers of an event: a row for each sub-event, a column for each variation (the CItemTable of libpk/CItem.h)
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual unsigned long GetVariationCount(unsigned long subEvent) = 0;            // slot 4
    virtual unsigned long GetSubEventCount() = 0;                                   // slot 5
    virtual CDriver* GetDriver(unsigned long subEvent, unsigned long variation) = 0;// slot 6
    virtual CDriver* GetItem(unsigned long index) = 0;                              // slot 7
};
class CNamedEntry {                                 // what Find returns: an event of a bank
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual CSoundDriverList* GetList() = 0;        // slot 5
};

class PKCEventTriggers : public LHA::CEventTriggers {
public:
    PKCEventTriggers(CSoundSystem* owner);                                                              // 0x00C19E40
    virtual unsigned int GetHashCode(const char* text);                                                 // slot 0: 0x00C19970
    virtual LHA::CDriver* GetDriver(const LHA::CET& event, unsigned int subEvent, unsigned int variation);  // slot 1: 0x00C19AD0
    virtual int GetSubEventCount(const LHA::CET& event);                                                // slot 2: 0x00C19B70
    virtual int GetVariationCount(const LHA::CET& event, unsigned int subEvent);                        // slot 3: 0x00C19C10
    virtual float GetRange(const LHA::CET& event);                                                      // slot 4: 0x00C199A0
    virtual int GetEventTriggers(LHA::CBank* bank, LHA::CEventTriggers::CCallback& callback);           // slot 5: 0x00C19D90
    virtual int GetTextEventTriggerCount(LHA::CBank* bank);                                             // slot 6: 0x00C19CB0
    virtual int GetNumEventTriggerCount(LHA::CBank* bank);                                              // slot 7: 0x00C19D20
    CItemDispatcher* GetScope(LHA::CBank* bank);                                                        // 0x00C19680
    CNamedEntry* Find(const LHA::CET& event);                                                           // 0x00C196A0
    CDriver* GetEntryDriver(CNamedEntry* entry, unsigned int subEvent, unsigned int variation);         // 0x00C19760
    int GetEntrySubEventCount(CNamedEntry* entry);                                                      // 0x00C19850
    int GetEntryVariationCount(CNamedEntry* entry, unsigned int subEvent);                              // 0x00C198C0
    CSoundSystem* m_pOwner;                                                                             // +0x04
};
#endif // FABLE_LIBPK_PKCEVENTTRIGGERS_H
