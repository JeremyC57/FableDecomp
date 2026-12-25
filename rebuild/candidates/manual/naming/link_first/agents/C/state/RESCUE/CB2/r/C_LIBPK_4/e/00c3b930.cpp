// SSampleHeader::SSampleHeader() -- default constructor of the 0x20-byte sample record of a libpk sound bank: every word and half-word zero, the name empty
// Leaf: ??0SSampleHeader@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B930, 39 bytes.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the sample record of libpk/CBankProcessor.h; CBankRecordList<SSampleHeader>::Transfer 0x00C2F7D0 builds its
//   records with it.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "libpk/CBankProcessor.h"
SSampleHeader::SSampleHeader()
    : m_number(0), m_length(0), m_dataOffset(0), m_channels(0), m_formatTag(0), m_sampleRate(0), m_loopStart(0), m_loopEnd(0)
{
}
