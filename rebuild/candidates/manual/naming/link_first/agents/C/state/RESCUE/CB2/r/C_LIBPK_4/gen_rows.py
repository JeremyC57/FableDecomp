R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_LIBPK_4/e/'
ID='// Identity (descriptive; libpk is in no PDB and has no RTTI): '
REC='''#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_CSTRING_BUILDERS
'''
D='#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR\n'
T='#define FABLE_RETAIL_PKSERIALISECPARSER_FULL\n'; C=''
BP='#include "libpk/CBankProcessor.h"\n'
V='#define FABLE_RETAIL_CEVENTRECORD_VALUES\n#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS\n'
def w(a,t): open(R+a+'.cpp','w').write(t)
def ret(a,n,x=''): return '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes%s.\n'%(a.upper(),n,x)
w('00c31970','''// PKSerialiseCParser::PKSerialiseCParser(IDataStream* reader) -- libpk's serialise parser for reading: keeps the reader, no writer
// Leaf: ??0PKSerialiseCParser@@QAE@PAUIDataStream@@@Z
'''+ret('00c31970',18,', `ret 4`, returns this')+ID+'''the only caller, PKSerialiseLoad<CBankData> 0x00C17940, makes the parser from its memory stream and hands it to
//   CBankData::Transfer 0x00C2EE80; IsReading 0x00C31960 tests the first word.
'''+C+'''#include "libpk/PKSerialiseCParser.h"
PKSerialiseCParser::PKSerialiseCParser(IDataStream* reader)
    : Reader(reader), Writer(0)
{
}
''')
w('00c31990','''// PKSerialiseCParser::PKSerialiseCParser(CRequest_00c09110* writer) -- libpk's serialise parser for writing: no reader, keeps the writer
// Leaf: ??0PKSerialiseCParser@@QAE@PAUCRequest_00c09110@@@Z
'''+ret('00c31990',18,', `ret 4`, returns this')+ID+'''the only caller, SerialiseBankMetaData 0x00C17820, makes the parser from its second argument and hands it to
//   CBankData::Transfer 0x00C2EE80. The writer is the one that ValidateWriter 0x00C31A70 returns.
'''+C+'''#include "libpk/PKSerialiseCParser.h"
PKSerialiseCParser::PKSerialiseCParser(CRequest_00c09110* writer)
    : Reader(0), Writer(writer)
{
}
''')
for a,n,ty,sz,why,m in (('00c31b60','TransferLong','long*',4,'SSampleHeader::Serialise 0x00C3B850 sends the two loop points through it and SDriverRecord::Serialise 0x00C3B970 the loop count and the frequency divisor, all of type long or int','J'),
 ('00c31b70','TransferShort','unsigned short*',2,'SSampleHeader::Serialise 0x00C3B850 sends the channel count and the format tag through it, SDriverRecord::Serialise 0x00C3B970 its eight half-words','G'),
 ('00c31b80','TransferFloat','float*',4,'SDriverRecord::Serialise 0x00C3B970, the only caller, sends the two distances through it','M')):
    w(a,'''// PKSerialiseCParser::%s(%s value) -- libpk's serialise parser: transfer one value of %d bytes
// Leaf: ?%s@PKSerialiseCParser@@QAE_NPA%s@Z
'''%(n,ty,sz,n,m)+ret(a,15,', `ret 4`')+ID+why+'''.
//   The sister of the landed TransferSize 0x00C31B50, which has the same body.
// Callee: Transfer 0x00C31B30.
'''+'''#include "libpk/PKSerialiseCParser.h"
bool PKSerialiseCParser::%s(%s value)
{
    return Transfer(value, %d);
}
'''%(n,ty,sz))
w('00c31810','''// PKCAutoDeleteArray<unsigned long>::Resize(unsigned long count) -- libpk's owner of an array: a new block with the old elements, or none for a count of zero
// Leaf: ?Resize@?$PKCAutoDeleteArray@K@@QAEXK@Z
'''+ret('00c31810',325,', `ret 4`, EH frame')+'// Flags: /EHsc\n'+ID+'''the trace string names libpk\\PKCAutoDeleteArray.h line 57, and libpk names a class after its file. The element
//   type is the one of CEventRecord, whose Serialise 0x00C3B7A0 resizes its values with it. The twin for unsigned short is 0x00C169D0.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
void* __cdecl operator new[](unsigned int size);                // 0x00BFEB22
void __cdecl operator delete[](void* block);                    // 0x00BFEB1C
#include "engine/CString.h"
#include "libpk/PKCAutoDeleteArray.h"
template <class T> void PKCAutoDeleteArray<T>::Resize(unsigned long count)
{
    if (count == Count)
        return;
    if (count == 0) {
        if (Count) {
            delete[] Data;
            Data = 0;
        }
        Count = 0;
        return;
    }
    T* block = new T[count];
    if (!block) {
        {
            CString line;
            line << "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDeleteArray.h" << "(" << 57L << ") : " << "EMEM" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    unsigned long keep = count; if (Count < count) keep = Count;
    if (keep != 0) {
        for (unsigned long i = 0; i < keep; ++i)
            block[i] = Data[i];
    }
    if (Data)
        delete[] Data;
    Data = block;
    Count = count;
}
template void PKCAutoDeleteArray<unsigned long>::Resize(unsigned long);
''')
w('00c2ebc0','''// PKCAutoDeleteArray<unsigned long>::operator[](unsigned long index) -- libpk's owner of an array: report an index out of range, return the element
// Leaf: ??A?$PKCAutoDeleteArray@K@@QAEAAKK@Z
'''+ret('00c2ebc0',241,', `ret 4`, EH frame')+'// Flags: /EHsc\n'+ID+'''the trace string names libpk\\PKCAutoDeleteArray.h line 77, and libpk names a class after its file. The landed
//   caller 0x00C2E7A0 has this name for it. The twin for unsigned short is 0x00C16B10.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
#include "engine/CString.h"
#include "libpk/PKCAutoDeleteArray.h"
template <class T> T& PKCAutoDeleteArray<T>::operator[](unsigned long index)
{
    if (!(index < Count)) {
        {
            CString line;
            line << "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDeleteArray.h" << "(" << 77L << ") : " << "Index " << index << " is out of range (" << Count << ")" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return Data[index];
}
template unsigned long& PKCAutoDeleteArray<unsigned long>::operator[](unsigned long);
''')
ALLOC='#define FABLE_RETAIL_CSTRING_ALLOCCOPY\n'
w('00c3b930','''// SSampleHeader::SSampleHeader() -- default constructor of the 0x20-byte sample record of a libpk sound bank: every word and half-word zero, the name empty
// Leaf: ??0SSampleHeader@@QAE@XZ
'''+ret('00c3b930',39)+ID+'''the sample record of libpk/CBankProcessor.h; CBankRecordList<SSampleHeader>::Transfer 0x00C2F7D0 builds its
//   records with it.
'''+REC+ALLOC+D+BP+'''SSampleHeader::SSampleHeader()
    : m_number(0), m_length(0), m_dataOffset(0), m_channels(0), m_formatTag(0), m_sampleRate(0), m_loopStart(0), m_loopEnd(0)
{
}
''')
w('00c3b840','''// SSampleHeader::~SSampleHeader() -- destroys the name of the sample record
// Leaf: ??1SSampleHeader@@QAE@XZ
'''+ret('00c3b840',8,': `add ecx,4 ; jmp 0x00C0BA40`')+ID+'''the sample record of libpk/CBankProcessor.h, whose only member with a destructor is the CString at +4.
// Callee: CString::~CString() 0x00C0BA40.
'''+REC+BP+'''SSampleHeader::~SSampleHeader()
{
}
''')
w('00c3b960','''// SDriverRecord::~SDriverRecord() -- destroys the string of the driver record
// Leaf: ??1SDriverRecord@@QAE@XZ
'''+ret('00c3b960',8,': `add ecx,8 ; jmp 0x00C0BA40`')+ID+'''the driver record of libpk/CBankProcessor.h, whose only member with a destructor is the CString at +8.
// Callee: CString::~CString() 0x00C0BA40.
'''+REC+'#define FABLE_RETAIL_SDRIVERRECORD_NAME\n'+BP+'''SDriverRecord::~SDriverRecord()
{
}
''')
w('00c3b850','''// SSampleHeader::Serialise(PKSerialiseCParser& parser) -- transfers the sample record field by field
// Leaf: ?Serialise@SSampleHeader@@QAE_NAAVPKSerialiseCParser@@@Z
'''+ret('00c3b850',161,', `ret 4`')+ID+'''the sample record of libpk/CBankProcessor.h. Its visitor 0x00C2ED90 and CBankRecordList<SSampleHeader>::Transfer
//   0x00C2F7D0 call it. The calls give the types: TransferSize 0x00C31B50, TransferString 0x00C31B90, TransferShort 0x00C31B70, TransferLong 0x00C31B60.
'''+REC+T+BP+'''bool SSampleHeader::Serialise(PKSerialiseCParser& parser)
{
    return parser.TransferSize(&m_number) && parser.TransferString(m_fileName) && parser.TransferSize(&m_length)
        && parser.TransferSize(&m_dataOffset) && parser.TransferShort(&m_channels) && parser.TransferShort(&m_formatTag)
        && parser.TransferSize(&m_sampleRate) && parser.TransferLong(&m_loopStart) && parser.TransferLong(&m_loopEnd);
}
''')
w('00c3b7a0','''// CEventRecord::Serialise(PKSerialiseCParser& parser) -- transfers the name of the event record, the number of its values, then each value
// Leaf: ?Serialise@CEventRecord@@QAE_NAAVPKSerialiseCParser@@@Z
'''+ret('00c3b7a0',149,', `ret 4`')+ID+'''the event record of libpk/CBankProcessor.h. Its visitor 0x00C2EDF0 and CBankRecordList<CEventRecord>::Transfer
//   0x00C2FC70 call it.
// Callees: IsReading 0x00C31960, TransferSize 0x00C31B50, TransferString 0x00C31B90; PKCAutoDeleteArray<unsigned long>::Resize 0x00C31810 and operator[] 0x00C2EBC0.
// Shape: the count stands in the dead argument slot; the reading arm falls through.
'''+REC+T+V+BP+'''bool CEventRecord::Serialise(PKSerialiseCParser& parser)
{
    if (!parser.TransferString(m_name))
        return false;
    unsigned long count;
    if (parser.IsReading()) {
        if (!parser.TransferSize(&count))
            return false;
        m_values.Resize(count);
    } else {
        count = m_values.Count;
        if (!parser.TransferSize(&count))
            return false;
    }
    for (unsigned long i = 0; i < m_values.Count; ++i) {
        if (!parser.TransferSize(&m_values[i]))
            return false;
    }
    return true;
}
''')
w('00c3b690','''// CEventRecord::CEventRecord() -- an empty name and no values
// Leaf: ??0CEventRecord@@QAE@XZ
'''+ret('00c3b690',19)+ID+'''the event record of libpk/CBankProcessor.h; CBankRecordList<CEventRecord>::Transfer 0x00C2FC70 builds its
//   records with it.
'''+REC+ALLOC+D+V+BP+'''CEventRecord::CEventRecord()
{
}
''')
w('00c3b6b0','''// CEventRecord::~CEventRecord() -- frees the values, then destroys the name
// Leaf: ??1CEventRecord@@QAE@XZ
'''+ret('00c3b6b0',91,', EH frame')+'// Flags: /EHsc\n'+ID+'''the event record of libpk/CBankProcessor.h; the landed caller 0x00C2E960 has this name for it.
// Callees: operator delete[] 0x00BFEB1C, in the destructor of the array (expanded), and CString::~CString() 0x00C0BA40.
void __cdecl operator delete[](void* block);                    // 0x00BFEB1C
'''+REC+V+'#define FABLE_RETAIL_PKCAUTODELETEARRAY_VECTOR_DELETE\n'+BP+'''CEventRecord::~CEventRecord()
{
}
''')
w('00c3b710','''// CEventRecord::CEventRecord(const CEventRecord& other) -- copies the name, then the values one by one
// Leaf: ??0CEventRecord@@QAE@ABU0@@Z
'''+ret('00c3b710',140,', `ret 4`, EH frame')+'// Flags: /EHsc\n'+ID+'''the event record of libpk/CBankProcessor.h.
// Callees: CString's copy constructor 0x00C0DAB0; PKCAutoDeleteArray<unsigned long>::Resize 0x00C31810 and operator[] 0x00C2EBC0. The count is read again in each round.
'''+REC+V+'#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENT\n#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENTTRIGGER\n#define FABLE_RETAIL_PKCAUTODELETEARRAY_VECTOR_DELETE\nvoid __cdecl operator delete[](void* block);                    // 0x00BFEB1C\n'+BP+'''CEventRecord::CEventRecord(const CEventRecord& other)
    : m_name(other.m_name)
{
    m_values.Resize(other.m_values.Count);
    for (unsigned long i = 0; i < m_values.Count; ++i)
        m_values[i] = const_cast<CEventRecord&>(other).m_values[i];
}
''')
for a,c,d in (('00c2ef90','SSampleHeader','00C3B840'),('00c2efc0','SDriverRecord','00C3B960'),('00c2eff0','CEventRecord','00C3B6B0')):
    w(a,'''// %s's scalar deleting destructor -- the compiler writes it for `delete`
// Leaf: ??_G%s@@QAEPAXI@Z
'''%(c,c)+ret(a,30,', `ret 4`')+ID+'''it calls the destructor of the record, 0x%s, and frees the block. Nothing in Fable.exe refers to it.
// Callees: ~%s 0x%s, operator delete 0x00BFE9BC.
'''%(d,c,d)+REC+BP+'''void Delete%s(%s* record)   // emission helper, not a retail function
{
    delete record;
}
'''%(c,c))
w('00c2ee80','''// CBankData::Transfer(PKSerialiseCParser& parser) -- transfers a sound bank's data: the version 1, then the samples, the drivers and the events
// Leaf: ?Transfer@CBankData@@QAE_NAAVPKSerialiseCParser@@@Z
'''+ret('00c2ee80',76,', `ret 4`')+ID+'''the callers 0x00C17940 and 0x00C17820 hand it a CBankData and their parser, and it passes the three record lists
//   at +0x00, +0x10 and +0x20 of libpk/CBankProcessor.h.
// Callees: PKSerialiseCParser::TransferVersion 0x00C31D40; CBankRecordList<T>::Transfer 0x00C2F7D0, 0x00C2FA20 and 0x00C2FC70.
'''+REC+T+'#define FABLE_RETAIL_CBANKDATA_TRANSFER\n'+BP+'''bool CBankData::Transfer(PKSerialiseCParser& parser)
{
    return parser.TransferVersion(1) && m_samples.Transfer(&parser) && m_drivers.Transfer(&parser) && m_events.Transfer(&parser);
}
''')
w('00c17820','''// SerialiseBankMetaData(CBankData* data, CRequest_00c09110* request) -- writes a sound bank's data through a parser made from the writer
// Leaf: ?SerialiseBankMetaData@@YI_NPAUCBankData@@PAUCRequest_00c09110@@@Z
'''+ret('00c17820',33,', fastcall')+ID+'''the name of the landed caller LoadBank 0x00C17260.
// Callees: PKSerialiseCParser's constructor for a writer 0x00C31990, CBankData::Transfer 0x00C2EE80.
'''+REC+T+C+'#define FABLE_RETAIL_CBANKDATA_TRANSFER\n'+BP+'''bool __fastcall SerialiseBankMetaData(CBankData* data, CRequest_00c09110* request)
{
    PKSerialiseCParser parser(request);
    return data->Transfer(parser);
}
''')

w('00c3b970',"""// SDriverRecord::Serialise(PKSerialiseCParser& parser) -- transfers the driver record field by field
// Leaf: ?Serialise@SDriverRecord@@QAE_NAAVPKSerialiseCParser@@@Z
"""+ret('00c3b970',294,', `ret 4`')+ID+"""the driver record of libpk/CBankProcessor.h. Its visitor 0x00C2EDC0 and CBankRecordList<SDriverRecord>::Transfer
//   0x00C2FA20 call it. The calls give the types: TransferSize 0x00C31B50, TransferString 0x00C31B90, TransferShort 0x00C31B70, TransferLong 0x00C31B60, TransferFloat 0x00C31B80.
"""+REC+T+'#define FABLE_RETAIL_SDRIVERRECORD_NAME\n'+BP+"""bool SDriverRecord::Serialise(PKSerialiseCParser& parser)
{
    return parser.TransferSize(&m_number) && parser.TransferSize(&m_sample) && parser.TransferString(m_name)
        && parser.TransferShort(&driverGroup) && parser.TransferShort(&group) && parser.TransferSize(&priority) && parser.TransferLong(&loopCount)
        && parser.TransferShort(&pitchSendFaders) && parser.TransferShort(&gainSendFaders) && parser.TransferShort(&gain) && parser.TransferShort(&pitch)
        && parser.TransferShort(&pitchVar) && parser.TransferShort(&flags)
        && parser.TransferFloat(&minDist) && parser.TransferFloat(&maxDist) && parser.TransferLong(&frequencyDivisor);
}
""")
w('00c3baf0',"""// SDriverRecord::SDriverRecord() -- default constructor of the 0x30-byte driver record of a libpk sound bank: every word and half-word zero, the string empty
// Leaf: ??0SDriverRecord@@QAE@XZ
"""+ret('00c3baf0',66)+ID+"""the driver record of libpk/CBankProcessor.h; CBankRecordList<SDriverRecord>::Transfer 0x00C2FA20 builds its
//   records with it.
"""+REC+ALLOC+D+'#define FABLE_RETAIL_SDRIVERRECORD_NAME\n'+BP+"""SDriverRecord::SDriverRecord()
    : m_number(0), m_sample(0), driverGroup(0), group(0), priority(0), loopCount(0), pitchSendFaders(0), gainSendFaders(0), gain(0), pitch(0),
      flags(0), pitchVar(0), minDist(0), maxDist(0), frequencyDivisor(0)
{
}
""")
