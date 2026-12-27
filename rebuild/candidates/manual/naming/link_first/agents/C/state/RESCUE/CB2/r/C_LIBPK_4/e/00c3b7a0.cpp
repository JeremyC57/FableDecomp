// CEventRecord::Serialise(PKSerialiseCParser& parser) -- transfers the name of the event record, the number of its values, then each value
// Leaf: ?Serialise@CEventRecord@@QAE_NAAVPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B7A0, 149 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the event record of libpk/CBankProcessor.h. Its visitor 0x00C2EDF0 and CBankRecordList<CEventRecord>::Transfer
//   0x00C2FC70 call it.
// Callees: IsReading 0x00C31960, TransferSize 0x00C31B50, TransferString 0x00C31B90; PKCAutoDeleteArray<unsigned long>::Resize 0x00C31810 and operator[] 0x00C2EBC0.
// Shape: the count stands in the dead argument slot; the reading arm falls through.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_PKSERIALISECPARSER_FULL
#define FABLE_RETAIL_CEVENTRECORD_VALUES
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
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
