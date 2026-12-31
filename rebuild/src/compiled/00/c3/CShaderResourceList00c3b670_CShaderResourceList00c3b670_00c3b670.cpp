// Leaf: ??0CEventRecord@@QAE@ABVCString@@@Z
// CEventRecord::CEventRecord(const CString& name) -- the record of a sound event: copies the name, the array of sample numbers starts empty
// Naming (R1, 2026-12-24): the self was ??0CShaderResourceList_00c3b670@@QAE@ABU0@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B670, 25 bytes. Callee: CString::CString(const CString&) @ 0x00C0DAB0. No EH frame.
// Descriptive name (libpk has no PDB): the 12-byte record of libpk/CBankProcessor.h; the factory 0x00C31710 of PKCAutoMap.h builds one.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_CEVENTRECORD_NAME_CTOR_ONE
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/CBankProcessor.h"

CEventRecord::CEventRecord(const CString& name)
    : m_name(name)
{
}
