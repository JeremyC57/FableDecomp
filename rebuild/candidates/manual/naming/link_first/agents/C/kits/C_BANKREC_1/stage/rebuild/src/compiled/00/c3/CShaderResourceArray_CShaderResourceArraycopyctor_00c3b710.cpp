// CEventRecord::CEventRecord(const CEventRecord& other) -- copies the name, then the values one by one
// Leaf: ??0CEventRecord@@QAE@ABU0@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B710, 140 bytes, EH-framed. Called by CBankProcessor::AddSubEvent 0x00C2E960.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is the one of libpk/CBankProcessor.h.
#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENT
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/CBankProcessor.h"

CEventRecord::CEventRecord(const CEventRecord& other)
    : m_name(other.m_name)
{
    m_values.Resize(other.m_values.Count);
    for (unsigned long i = 0; i < m_values.Count; ++i)
        m_values[i] = const_cast<PKCAutoDeleteArray<unsigned long>&>(other.m_values)[i];
}
