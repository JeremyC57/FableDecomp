// SDriverRecord::~SDriverRecord() -- destroys the string of the driver record
// Leaf: ??1SDriverRecord@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B960, 8 bytes: `add ecx,8 ; jmp 0x00C0BA40`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the driver record of libpk/CBankProcessor.h, whose only member with a destructor is the CString at +8.
// Callee: CString::~CString() 0x00C0BA40.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#include "libpk/CBankProcessor.h"
SDriverRecord::~SDriverRecord()
{
}
