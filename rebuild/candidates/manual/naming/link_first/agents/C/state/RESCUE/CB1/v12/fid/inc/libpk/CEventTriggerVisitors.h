#ifndef FABLE_LIBPK_CEVENTTRIGGERVISITORS_H
#define FABLE_LIBPK_CEVENTTRIGGERVISITORS_H
// The two visitors that PKCEventTriggers::GetEventTriggers 0x00C19D90 sends over the text triggers and the numeric triggers of a bank.
// Names descriptive (no PDB holds this part of libpk): each visitor is named after the LHA::CEventTriggers::CCallback method (both PDBs)
// that its slot 0 calls. Members and slot order come from the retail bytes.
//   vtable 0x012B2F88  CTextEventTriggerVisitor     slot 0 0x00C19E90, slot 1 0x00C19F20; the destructor alone 0x00C19F00
//   vtable 0x012B2F90  CNumericEventTriggerVisitor  slot 0 0x00C19EE0, slot 1 0x00C19F40; the destructor alone 0x00C19F10
// Both destructors are empty and store only the base vtable 0x012B260C; they are defined in the file of 0x00C19D90.
#include "engine/CItemVisitor.h"
#include "engine/LHA_CEventTriggers.h"

class CTextEventTriggerItem {                   // an entry of the text trigger list
public:
    virtual void Method0();
    virtual const unsigned int* GetHash();      // slot 1
    virtual const char* const* GetText();       // slot 2
};
class CNumericEventTriggerItem {                // an entry of the numeric trigger list
public:
    virtual const unsigned int* GetId();        // slot 0
};

class CTextEventTriggerVisitor : public CItemVisitor {
public:
    LHA::CEventTriggers::CCallback* m_pCallback;                // +4
    CTextEventTriggerVisitor(LHA::CEventTriggers::CCallback* callback) : m_pCallback(callback) { }
    virtual void Visit(CItem* item);
    virtual ~CTextEventTriggerVisitor();            // 0x00C19F00
};
class CNumericEventTriggerVisitor : public CItemVisitor {
public:
    LHA::CEventTriggers::CCallback* m_pCallback;                // +4
    CNumericEventTriggerVisitor(LHA::CEventTriggers::CCallback* callback) : m_pCallback(callback) { }
    virtual void Visit(CItem* item);
    virtual ~CNumericEventTriggerVisitor();         // 0x00C19F10
};
#endif
