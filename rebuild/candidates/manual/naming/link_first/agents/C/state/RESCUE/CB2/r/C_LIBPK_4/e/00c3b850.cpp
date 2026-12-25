// SSampleHeader::Serialise(PKSerialiseCParser& parser) -- transfers the sample record field by field
// Leaf: ?Serialise@SSampleHeader@@QAE_NAAVPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B850, 161 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the sample record of libpk/CBankProcessor.h. Its visitor 0x00C2ED90 and CBankRecordList<SSampleHeader>::Transfer
//   0x00C2F7D0 call it. The calls give the types: TransferSize 0x00C31B50, TransferString 0x00C31B90, TransferShort 0x00C31B70, TransferLong 0x00C31B60.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_PKSERIALISECPARSER_FULL
#include "libpk/CBankProcessor.h"
bool SSampleHeader::Serialise(PKSerialiseCParser& parser)
{
    return parser.TransferSize(&m_number) && parser.TransferString(m_fileName) && parser.TransferSize(&m_length)
        && parser.TransferSize(&m_dataOffset) && parser.TransferShort(&m_channels) && parser.TransferShort(&m_formatTag)
        && parser.TransferSize(&m_sampleRate) && parser.TransferLong(&m_loopStart) && parser.TransferLong(&m_loopEnd);
}
