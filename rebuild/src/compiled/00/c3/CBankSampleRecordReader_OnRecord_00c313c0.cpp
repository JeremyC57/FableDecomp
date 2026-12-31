// CBankSampleRecordReader::OnRecord(CLoadLog* log, const void* record) -- copies one bank sample record into the bank's sample map entry for its key (finding it or creating it): the name, the two shorts, and every optional field the record's flag word marks present (absent ones get their defaults), plus the derived entry flags
// Leaf: ?OnRecord@CBankSampleRecordReader@@UAEXPAVCLoadLog@@PBX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C313C0, 412 bytes, thiscall `ret 8`; the only slot of the one-slot vtable 0x012B4D34,
//   the second record reader the landed ReadBankData 0x00C30F60 hands to the table loader (spelling bound there). The
//   first argument is never read. Descriptive name (libpk has no PDB or RTTI).
// Callees: the driver list's FindByKey (slot 17), CDriverRecordMap::CreateEntry 0x00C31560 (a record of 0x30 bytes, constructor 0x00C3BAA0),
//   CString::operator=(const char*) 0x00C0C200.
// Shape: the landed CWaveDataReader::OnRecord 0x00C31230 shape -- the key homed in the dead record argument slot, the
//   find-or-create an inline early-return member.
// agentNF57 (q10408): class named CBankSampleRecordReader (descriptive: libpk has no PDB or RTTI and no string, PDB name set, FSE
//   manifest or libpk header names it). It copies each "LHAudioBankSampleTable" record (the table CAudioBankTableReader::Load
//   0x00C3BB50 walks) into the bank's sample map; ReadBankData 0x00C30F60 builds it as a temporary (out-of-line ctor 0x00C311C0
//   stores vtable 0x012B4D34 and the CBankData*). Was the placeholder CUnprovenRecordReader_012b4d34.
// NF44 (round 6): the local `struct CString` stand-in replaced by the shared engine/CString.h (FABLE_RETAIL_CSEGMENTFILE_PASS23: the MFC
// `const CString& operator=(const char*)`), so the assignment binds ??4CString@@QAEABV0@PBD@Z at 0x00C0C200.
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
#define FABLE_RETAIL_CDRIVERRECORDMAP
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CBankProcessor.h"

struct SBankSampleRecord_00c313c0 {                 // 0x280 bytes
    unsigned char  _pad000[0x104];
    unsigned long  m_key;                           // +0x104 the number of the driver
    long           m_108;                           // +0x108
    unsigned char  _pad10c[0xc];
    short          m_118;                           // +0x118
    short          m_11a;                           // +0x11a
    unsigned char  _pad11c[0x24];
    char           m_name[0x100];                   // +0x140
    long           m_240;                           // +0x240
    unsigned long  m_present;                       // +0x244 (which optional fields follow)
    long           m_248;                           // +0x248
    unsigned char  _pad24c[4];
    short          m_250;                           // +0x250
    unsigned char  _pad252[2];
    short          m_254;                           // +0x254
    unsigned char  _pad256[2];
    unsigned char  m_258;                           // +0x258
    unsigned char  _pad259[3];
    short          m_25c;                           // +0x25c
    unsigned char  _pad25e[2];
    short          m_260;                           // +0x260
    unsigned char  _pad262[2];
    short          m_264;                           // +0x264
    unsigned char  _pad266[2];
    float          m_268;                           // +0x268
    float          m_26c;                           // +0x26c
    unsigned char  _pad270[4];
    long           m_274;                           // +0x274
    long           m_278;                           // +0x278
    long           m_27c;                           // +0x27c
};

struct Callback {
    virtual void OnRecord(CLoadLog* log, const void* record) = 0;
};
struct CBankSampleRecordReader : Callback {  // vtable 0x012B4D34
    CBankData* m_pData;                             // +0x04
    virtual void OnRecord(CLoadLog* log, const void* record);
};

void CBankSampleRecordReader::OnRecord(CLoadLog* log, const void* data)
{
    const SBankSampleRecord_00c313c0* record = (const SBankSampleRecord_00c313c0*)data;
    unsigned long number = record->m_key;
    SDriverRecord* entry = static_cast<CDriverRecordMap&>(m_pData->m_drivers).Get(&number);
    entry->flagWord = 0;
    entry->m_sample = record->m_108;
    entry->m_name = record->m_name;
    entry->driverGroup = record->m_11a;
    entry->group = record->m_118;
    if (record->m_278 != 0)
        entry->flagWord |= 4;
    if (!(record->m_present & 0x400) || record->m_274 != 2)
        entry->flagWord |= 8;
    entry->loopCount = 0;
    if (record->m_present & 0x40)
        entry->loopCount = record->m_248;
    entry->maxDist = 0;
    if (record->m_present & 0x100) {
        entry->maxDist = record->m_26c;
        entry->flagWord |= 0x20;
    }
    entry->minDist = 0;
    if (record->m_present & 0x80) {
        entry->minDist = record->m_268;
        entry->flagWord |= 0x10;
    }
    entry->pitch = 100;
    if (record->m_present & 1)
        entry->pitch = record->m_260;
    entry->pitchVar = record->m_264;
    entry->priority = 1;
    if (record->m_240 != 0)
        entry->priority = record->m_240;
    entry->frequencyDivisor = 1;
    if (record->m_27c != -1)
        entry->frequencyDivisor = record->m_27c;
    entry->gain = 0x7f;
    if (record->m_present & 0x20)
        entry->gain = record->m_25c;
    entry->gainSendFaders = 0;
    if (record->m_present & 8)
        entry->gainSendFaders = record->m_254;
    entry->pitchSendFaders = 0;
    if (record->m_present & 4)
        entry->pitchSendFaders = record->m_250;
    if (record->m_present & 0x10) {
        if (record->m_258 & 1)
            entry->flagWord |= 1;
        if (record->m_258 & 2)
            entry->flagWord |= 2;
    }
}