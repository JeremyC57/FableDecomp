// CDriverRecordWriter::Visit(SDriverRecord* record) -- writes one record, unless an earlier one has failed
// Leaf: ?Visit@CDriverRecordWriter@@UAEXPAUSDriverRecord@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EDC0; slot 0 of the class table 0x012B4984.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is written by its Serialise 0x00C3B970.
// Naming (kit C_BANKREC_1): the self was ?Visit@CUnprovenTransferVisitor_00C2EDC0@@UAEXPAVCUnprovenTransferRecord_00C3B970@@@Z.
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

void CDriverRecordWriter::Visit(SDriverRecord* record)
{
    if (!Failures) {
        if (!record->Serialise(*Archive))
            ++Failures;
    }
}
