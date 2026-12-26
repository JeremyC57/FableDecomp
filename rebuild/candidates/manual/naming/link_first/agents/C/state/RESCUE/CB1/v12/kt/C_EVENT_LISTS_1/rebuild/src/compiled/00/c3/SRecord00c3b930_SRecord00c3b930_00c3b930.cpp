// SSampleHeader::SSampleHeader() -- an empty sample record: every number 0, the string empty
// Leaf: ??0SSampleHeader@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B930. Called by CRecordList<SSampleHeader>::Transfer 0x00C2F7D0.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is the one of libpk/CBankProcessor.h.
// Naming (kit C_BANKREC_1): the self was ??0SRecord_00c3b930@@QAE@XZ.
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

SSampleHeader::SSampleHeader()
    : m_number(0), m_length(0), m_dataOffset(0), m_channels(0), m_formatTag(0), m_sampleRate(0), m_loopStart(0), m_loopEnd(0)
{
}
