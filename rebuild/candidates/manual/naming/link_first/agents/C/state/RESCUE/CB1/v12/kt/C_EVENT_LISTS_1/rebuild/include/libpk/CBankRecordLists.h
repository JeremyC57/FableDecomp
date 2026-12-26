#ifndef FABLE_LIBPK_CBANKRECORDLISTS_H
#define FABLE_LIBPK_CBANKRECORDLISTS_H
// The three record lists of a bank file (CBankData): samples and drivers by number, events by name. Descriptive names (libpk has no PDB or RTTI).
// Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container (slots 0
// to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#endif
#ifndef FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#endif
#ifndef FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#endif
#ifndef FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#endif
#ifndef FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_BUILDERS
#endif
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#ifndef FABLE_RETAIL_LIBPK_BANK_RECORD_KEYS
#define FABLE_RETAIL_LIBPK_BANK_RECORD_KEYS
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRMorphable.h"
#include "libpk/CBankProcessor.h"


class CSampleHeaderList : public PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber> {   // table 0x012B4B48, over 0x012B4A70
public:
    CSampleHeaderList(long mode) : PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>(&m_container), m_container(mode) { }
    virtual ~CSampleHeaderList() { }
    PKCTRMorphable m_container;               // +0x08
};

class CDriverRecordList : public PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber> {   // table 0x012B4B90, over 0x012B4AB8
public:
    CDriverRecordList(long mode) : PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>(&m_container), m_container(mode) { }
    virtual ~CDriverRecordList() { }
    PKCTRMorphable m_container;               // +0x08
};

class CEventRecordList : public PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName> {   // table 0x012B4BD8, over 0x012B4B00
public:
    CEventRecordList(long mode) : PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>(&m_container), m_container(mode) { }
    virtual ~CEventRecordList() { }
    PKCTRMorphable m_container;               // +0x08
};

// The three members of CBankData: each has its list as a member and stores no table of its own. libpk/CBankProcessor.h models the same three as CBankRecordList<T>, derived from the list.
template <class T> struct CRecordListClass;
template <> struct CRecordListClass<SSampleHeader> { typedef CSampleHeaderList List; };
template <> struct CRecordListClass<SDriverRecord> { typedef CDriverRecordList List; };
template <> struct CRecordListClass<CEventRecord> { typedef CEventRecordList List; };
template <class T> class CRecordList {
public:
    CRecordList();                                          // 0x00C304F0 0x00C305E0 0x00C306D0
    ~CRecordList();                                         // 0x00C30550 0x00C30640 0x00C30730
#ifdef FABLE_RETAIL_CRECORDLIST_TRANSFER
    bool Transfer(PKSerialiseCParser* archive);             // 0x00C2F7D0 0x00C2FA20 0x00C2FC70
#endif
    typename CRecordListClass<T>::List m_list;              // +0x00
};

#ifdef FABLE_RETAIL_CBANKDATA_RECORD_LISTS
struct CBankData {                                          // 0x30 bytes
    CRecordList<SSampleHeader> m_samples;                   // +0x00
    CRecordList<SDriverRecord> m_drivers;                   // +0x10
    CRecordList<CEventRecord>  m_events;                    // +0x20
    CBankData();                                            // 0x00C2EED0
    ~CBankData();                                           // 0x00C2EF30
    bool Transfer(PKSerialiseCParser& parser);              // 0x00C2EE80
};
FABLE_STATIC_ASSERT_AT(200, sizeof(CBankData) == 0x30);
#endif

#endif // FABLE_LIBPK_CBANKRECORDLISTS_H
