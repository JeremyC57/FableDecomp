// SerialiseBankMetaData(CBankData* data, CRequest_00c09110* request) -- writes a sound bank's data through a parser made from the writer
// Leaf: ?SerialiseBankMetaData@@YI_NPAUCBankData@@PAUCRequest_00c09110@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C17820, 33 bytes, fastcall.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the name of the landed caller LoadBank 0x00C17260.
// Callees: PKSerialiseCParser's constructor for a writer 0x00C31990, CBankData::Transfer 0x00C2EE80.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_PKSERIALISECPARSER_FULL
#define FABLE_RETAIL_CBANKDATA_TRANSFER
#include "libpk/CBankProcessor.h"
bool __fastcall SerialiseBankMetaData(CBankData* data, CRequest_00c09110* request)
{
    PKSerialiseCParser parser(request);
    return data->Transfer(parser);
}
