// CBankData::Transfer(PKSerialiseCParser& parser) -- transfers a sound bank's data: the version 1, then the samples, the drivers and the events
// Leaf: ?Transfer@CBankData@@QAE_NAAVPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2EE80, 76 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the callers 0x00C17940 and 0x00C17820 hand it a CBankData and their parser, and it passes the three record lists
//   at +0x00, +0x10 and +0x20 of libpk/CBankProcessor.h.
// Callees: PKSerialiseCParser::TransferVersion 0x00C31D40; CBankRecordList<T>::Transfer 0x00C2F7D0, 0x00C2FA20 and 0x00C2FC70.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_PKSERIALISECPARSER_FULL
#define FABLE_RETAIL_CBANKDATA_TRANSFER
#include "libpk/CBankProcessor.h"
bool CBankData::Transfer(PKSerialiseCParser& parser)
{
    return parser.TransferVersion(1) && m_samples.Transfer(&parser) && m_drivers.Transfer(&parser) && m_events.Transfer(&parser);
}
