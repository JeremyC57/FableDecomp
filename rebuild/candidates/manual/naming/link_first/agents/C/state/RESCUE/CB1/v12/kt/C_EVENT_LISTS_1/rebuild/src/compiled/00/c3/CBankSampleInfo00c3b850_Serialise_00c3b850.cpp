// SSampleHeader::Serialise(PKSerialiseCParser& parser) -- reads or writes the fields of the record, one after the other
// Leaf: ?Serialise@SSampleHeader@@QAE_NAAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B850. Called by the record list's Transfer 0x00C2F7D0 and the writer's Visit 0x00C2ED90.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is the one of libpk/CBankProcessor.h.
// Naming (kit C_BANKREC_1): the self was ?Serialise@CBankSampleInfo_00c3b850@@QAE_NAAUCPKSerialiseParser_00c3b850@@@Z.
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

bool SSampleHeader::Serialise(PKSerialiseCParser& parser)
{
    return parser.TransferSize(&m_number) && parser.TransferString(m_fileName) && parser.TransferSize(&m_length)
        && parser.TransferSize(&m_dataOffset) && parser.TransferShort(&m_channels) && parser.TransferShort(&m_formatTag)
        && parser.TransferSize(&m_sampleRate) && parser.TransferLong(&m_loopStart) && parser.TransferLong(&m_loopEnd);
}
