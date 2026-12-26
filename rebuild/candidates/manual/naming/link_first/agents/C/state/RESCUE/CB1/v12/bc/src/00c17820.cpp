// SerialiseBankMetaData(CBankData* data, PKSerialiseCWriter* writer) -- writes a sound bank's data through a parser made from the writer
// Leaf: ?SerialiseBankMetaData@@YI_NPAUCBankData@@PAVPKSerialiseCWriter@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C17820, 33 bytes, fastcall.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the name of the landed caller LoadBank 0x00C17260.
// Callees: PKSerialiseCParser's constructor for a writer 0x00C31990, CBankData::Transfer 0x00C2EE80.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CRECORDLIST_TRANSFER
#define FABLE_RETAIL_CBANKDATA_RECORD_LISTS
#include "libpk/CBankRecordLists.h"

bool __fastcall SerialiseBankMetaData(CBankData* data, PKSerialiseCWriter* writer)
{
    PKSerialiseCParser parser(writer);
    return data->Transfer(parser);
}
