// SDriverRecord::Serialise(PKSerialiseCParser& parser) -- transfers the driver record field by field
// Leaf: ?Serialise@SDriverRecord@@QAE_NAAVPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B970, 294 bytes, `ret 4`.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the driver record of libpk/CBankProcessor.h. Its visitor 0x00C2EDC0 and CBankRecordList<SDriverRecord>::Transfer
//   0x00C2FA20 call it. The calls give the types: TransferSize 0x00C31B50, TransferString 0x00C31B90, TransferShort 0x00C31B70, TransferLong 0x00C31B60, TransferFloat 0x00C31B80.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_PKSERIALISECPARSER_FULL
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#include "libpk/CBankProcessor.h"
bool SDriverRecord::Serialise(PKSerialiseCParser& parser)
{
    return parser.TransferSize(&m_number) && parser.TransferSize(&m_sample) && parser.TransferString(m_name)
        && parser.TransferShort(&driverGroup) && parser.TransferShort(&group) && parser.TransferSize(&priority) && parser.TransferLong(&loopCount)
        && parser.TransferShort(&pitchSendFaders) && parser.TransferShort(&gainSendFaders) && parser.TransferShort(&gain) && parser.TransferShort(&pitch)
        && parser.TransferShort(&pitchVar) && parser.TransferShort(&flags)
        && parser.TransferFloat(&minDist) && parser.TransferFloat(&maxDist) && parser.TransferLong(&frequencyDivisor);
}
