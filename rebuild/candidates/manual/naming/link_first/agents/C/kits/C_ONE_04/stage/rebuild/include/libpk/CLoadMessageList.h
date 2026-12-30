#ifndef FABLE_LIBPK_CLOADMESSAGELIST_H
#define FABLE_LIBPK_CLOADMESSAGELIST_H
// The messages of a bank's load log in the order they were written (constructor of the log: 0x00C308F0). Descriptive names (libpk has no PDB or
// RTTI). Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container
// (slots 0 to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_BUILDERS
#endif
#ifndef FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "engine/CString.h"

#ifdef FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE
extern long g_nextMessageSerial;                            // opt-in (row 0x00C30840): 0x0143BB44, the serial number of the next message
#endif
struct CLoadMessage {
#ifdef FABLE_RETAIL_CLOADMESSAGE_CTOR_ONE
    CLoadMessage(bool error) : Error(error) { Sequence = g_nextMessageSerial++; }   // opt-in (row 0x00C30840): expanded there
#endif
    const unsigned long& GetSequence() const { return Sequence; }
    bool Error;                                             // +0x00
    CString Text;                                           // +0x04
    unsigned long Sequence;                                 // +0x08
};

class CLoadMessageList : public PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence> {   // table 0x012B4CC0, over 0x012B4C78
public:
    CLoadMessageList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>(&m_tree), m_tree(allocator) { }
    virtual ~CLoadMessageList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CLOADMESSAGELIST_H
