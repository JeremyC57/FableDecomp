// CEventRecord::CEventRecord(const CEventRecord& other) -- copies the name, then the values one by one
// Leaf: ??0CEventRecord@@QAE@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B710, 140 bytes, `ret 4`, EH frame.
// Flags: /EHsc
// Identity (descriptive; libpk is in no PDB and has no RTTI): the event record of libpk/CBankProcessor.h.
// Callees: CString's copy constructor 0x00C0DAB0; PKCAutoDeleteArray<unsigned long>::Resize 0x00C31810 and operator[] 0x00C2EBC0. The count is read again in each round.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CEVENTRECORD_VALUES
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENT
#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENTTRIGGER
#define FABLE_RETAIL_PKCAUTODELETEARRAY_VECTOR_DELETE
void __cdecl operator delete[](void* block);                    // 0x00BFEB1C
#include "libpk/CBankProcessor.h"
CEventRecord::CEventRecord(const CEventRecord& other)
    : m_name(other.m_name)
{
    m_values.Resize(other.m_values.Count);
    for (unsigned long i = 0; i < m_values.Count; ++i)
        m_values[i] = const_cast<CEventRecord&>(other).m_values[i];
}
