// CEventRecord::Serialise(PKSerialiseCParser& parser) -- reads or writes the fields of the record, one after the other
// Leaf: ?Serialise@CEventRecord@@QAE_NAAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B7A0. Called by the record list's Transfer 0x00C2FC70 and the writer's Visit 0x00C2EDF0.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is the one of libpk/CBankProcessor.h.
// Naming (kit C_BANKREC_1): the self was ?Serialise@CBankCriteria_00c3b7a0@@QAE_NAAUCPKSerialiseParser_00c3b7a0@@@Z.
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

bool CEventRecord::Serialise(PKSerialiseCParser& parser)
{
    if (!parser.TransferString(m_name))
        return false;
    unsigned long count;
    if (parser.IsReading()) {
        if (!parser.TransferSize(&count))
            return false;
        m_values.Resize(count);
    } else {
        count = m_values.Count;
        if (!parser.TransferSize(&count))
            return false;
    }
    for (unsigned long i = 0; i < m_values.Count; ++i) {
        if (!parser.TransferSize(&m_values[i]))
            return false;
    }
    return true;
}
