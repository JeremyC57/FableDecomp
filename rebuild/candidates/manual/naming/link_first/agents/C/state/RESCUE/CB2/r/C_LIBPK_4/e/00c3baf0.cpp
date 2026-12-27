// SDriverRecord::SDriverRecord() -- default constructor of the 0x30-byte driver record of a libpk sound bank: every word and half-word zero, the string empty
// Leaf: ??0SDriverRecord@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3BAF0, 66 bytes.
// Identity (descriptive; libpk is in no PDB and has no RTTI): the driver record of libpk/CBankProcessor.h; CBankRecordList<SDriverRecord>::Transfer 0x00C2FA20 builds its
//   records with it.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#include "libpk/CBankProcessor.h"
SDriverRecord::SDriverRecord()
    : m_number(0), m_sample(0), driverGroup(0), group(0), priority(0), loopCount(0), pitchSendFaders(0), gainSendFaders(0), gain(0), pitch(0),
      flags(0), pitchVar(0), minDist(0), maxDist(0), frequencyDivisor(0)
{
}
