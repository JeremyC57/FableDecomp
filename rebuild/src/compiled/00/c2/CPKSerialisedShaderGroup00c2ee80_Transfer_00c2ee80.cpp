// CBankData::Transfer(PKSerialiseCParser& parser) -- reads or writes the version (1) and the three record lists of a bank, and stops at the first that fails
// Leaf: ?Transfer@CBankData@@QAE_NAAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EE80, 76 bytes. Called at 0x00C17837 (writing) and 0x00C17A38 (reading: PKSerialiseLoad<CBankData>, which has this name for it).
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The lists stand at +0x00, +0x10 and +0x20, where the constructor 0x00C2EED0 builds them.
// Naming (kit C_BANKREC_1): the self was ?Transfer@CPKSerialisedShaderGroup_00c2ee80@@QAEHAAUPKSerialiseCParser@@@Z.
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
#define FABLE_RETAIL_CRECORDLIST_TRANSFER
#define FABLE_RETAIL_CBANKDATA_RECORD_LISTS
#include "libpk/CBankRecordLists.h"

bool CBankData::Transfer(PKSerialiseCParser& parser)
{
    return parser.TransferVersion(1) && m_samples.Transfer(&parser) && m_drivers.Transfer(&parser) && m_events.Transfer(&parser);
}
