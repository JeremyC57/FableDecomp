// SDriverRecord::Serialise(PKSerialiseCParser& parser) -- reads or writes the fields of the record, one after the other
// Leaf: ?Serialise@SDriverRecord@@QAE_NAAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B970. Called by the record list's Transfer 0x00C2FA20 and the writer's Visit 0x00C2EDC0.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is the one of libpk/CBankProcessor.h.
// Naming (kit C_BANKREC_1): the self was ?LoadAllShaders@CComplexShaderSet@X_00c3b970@@QAEHAAUCArchive@2@@Z.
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

bool SDriverRecord::Serialise(PKSerialiseCParser& parser)
{
    return parser.TransferSize(&m_number) && parser.TransferSize(&m_sample) && parser.TransferString(m_name)
        && parser.TransferShort(&driverGroup) && parser.TransferShort(&group) && parser.TransferSize(&priority)
        && parser.TransferLong(&loopCount) && parser.TransferShort(&pitchSendFaders) && parser.TransferShort(&gainSendFaders)
        && parser.TransferShort(&gain) && parser.TransferShort(&pitch) && parser.TransferShort(&pitchVar)
        && parser.TransferShort(&flagWord) && parser.TransferFloat(&minDist) && parser.TransferFloat(&maxDist)
        && parser.TransferLong(&frequencyDivisor);
}
