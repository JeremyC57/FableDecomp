// SDriverRecord::SDriverRecord() -- an empty driver record: every number 0, the string empty
// Leaf: ??0SDriverRecord@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3BAF0. Called by CRecordList<SDriverRecord>::Transfer 0x00C2FA20.
// Identity: descriptive; this part of libpk has no PDB and no RTTI. The record is the one of libpk/CBankProcessor.h.
// Naming (kit C_BANKREC_1): the self was ??0CUnprovenTransferRecord_00C3B970@@QAE@XZ.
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

SDriverRecord::SDriverRecord()
    : m_number(0), m_sample(0), driverGroup(0), group(0), priority(0), loopCount(0), pitchSendFaders(0), gainSendFaders(0),
      gain(0), pitch(0), flagWord(0), pitchVar(0), minDist(0), maxDist(0), frequencyDivisor(0)
{
}
