// PKCAutoDelete<CEventRecord>::Release() -- hands the record over; logs "Shouls have checked first..." when there is none
// Leaf: ?Release@?$PKCAutoDelete@UCEventRecord@@@@QAEPAUCEventRecord@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2F2B0. Called by CRecordList<CEventRecord>::Transfer 0x00C2FC70.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The trace string names PKCAutoDelete.h, line 42.
// Naming (kit C_BANKREC_1): the self was ?Release@?$PKCAutoDelete@VCUnprovenPKObject_00c2f2b0@@@@QAEPAVCUnprovenPKObject_00c2f2b0@@XZ.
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
#include <new>
#include "libpk/CBankProcessor.h"
#include "libpk/PKCAutoDelete.h"
template CEventRecord* PKCAutoDelete<CEventRecord>::Release();
