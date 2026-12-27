// CSampleHeaderWriter::Visit(SSampleHeader* record) -- writes one record, unless an earlier one has failed
// Leaf: ?Visit@CSampleHeaderWriter@@UAEXPAUSSampleHeader@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2ED90; slot 0 of the class table 0x012B497C.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is written by its Serialise 0x00C3B850.
// Naming (kit C_BANKREC_1): the self was ?Visit@CUnprovenTransferVisitor_00C2ED90@@UAEXPAVCUnprovenTransferRecord_00C3B850@@@Z.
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
#include "libpk/CBankRecordVisitors.h"

void CSampleHeaderWriter::Visit(SSampleHeader* record)
{
    if (!Failures) {
        if (!record->Serialise(*Archive))
            ++Failures;
    }
}
