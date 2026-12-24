// SSampleHeader::~SSampleHeader() -- destroys the name of the sample record
// Leaf: ??1SSampleHeader@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B840, 8 bytes: `add ecx,4 ; jmp 0x00C0BA40`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the sample record of libpk/CBankProcessor.h, whose only member with a destructor is the CString at +4.
// Callee: CString::~CString() 0x00C0BA40.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"
SSampleHeader::~SSampleHeader()
{
}
