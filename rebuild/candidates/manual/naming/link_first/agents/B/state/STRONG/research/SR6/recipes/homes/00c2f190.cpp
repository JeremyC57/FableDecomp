// Leaf: ?Release@?$PKCAutoDelete@USDriverRecord@@@@QAEPAUSDriverRecord@@XZ
// Flags: /EHsc
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include <new>
#include "libpk/CBankProcessor.h"
#include "libpk/PKCAutoDelete.h"
template SDriverRecord* PKCAutoDelete<SDriverRecord>::Release();
