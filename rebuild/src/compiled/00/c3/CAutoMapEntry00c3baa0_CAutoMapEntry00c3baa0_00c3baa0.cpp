// SDriverRecord::SDriverRecord(unsigned long number) -- the driver record of a bank with its number: every other word and half-word zero, the name the shared empty text.
// Leaf: ??0SDriverRecord@@QAE@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3BAA0, 72 bytes. Caller: CDriverRecordMap::CreateEntry 0x00C31560 (`new SDriverRecord(*number)`).
// Reads the shared empty-text pointer 0x0139C900. The default constructor of the same record is 0x00C3BAF0. Descriptive name (libpk has no PDB or RTTI).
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
#define FABLE_RETAIL_SDRIVERRECORD_NUMBER_CTOR
#include "libpk/CBankProcessor.h"

SDriverRecord::SDriverRecord(unsigned long number)
    : m_number(number), m_sample(0), driverGroup(0), group(0), priority(0), loopCount(0), pitchSendFaders(0), gainSendFaders(0),
      gain(0), pitch(0), flagWord(0), pitchVar(0), minDist(0), maxDist(0), frequencyDivisor(0)
{
}
