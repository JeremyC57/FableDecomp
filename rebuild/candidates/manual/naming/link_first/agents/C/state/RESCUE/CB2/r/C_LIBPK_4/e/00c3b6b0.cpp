// CEventRecord::~CEventRecord() -- frees the values, then destroys the name
// Leaf: ??1CEventRecord@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B6B0, 91 bytes, EH frame.
// Flags: /EHsc
// Identity (descriptive; libpk is in no PDB and has no RTTI): the event record of libpk/CBankProcessor.h; the landed caller 0x00C2E960 has this name for it.
// Callees: operator delete[] 0x00BFEB1C, in the destructor of the array (expanded), and CString::~CString() 0x00C0BA40.
void __cdecl operator delete[](void* block);                    // 0x00BFEB1C
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CEVENTRECORD_VALUES
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_VECTOR_DELETE
#include "libpk/CBankProcessor.h"
CEventRecord::~CEventRecord()
{
}
