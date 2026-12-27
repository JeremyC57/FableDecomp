import os,glob
L=os.environ['L']+'/v12/'; H=glob.glob(L+'kt/head_*')[0]+'/rebuild/'; D=L+'rv/'
def w(p,t): open(D+p,'w').write(t)
def rd(p): return open(p,newline='').read().replace('\r\n','\n')
def sub(t,a,b):
    assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
t=rd(H+'include/engine/PKSerialiseCParser.h')
t=sub(t,' IDataStream* ValidateReader();\n',''' IDataStream* ValidateReader();
#ifdef FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
 // Retail opt-in: the transfers that the records of a bank call. Each passes its value and the size in bytes to Transfer. Descriptive names; declarations only.
 bool IsReading();                                // 0x00C31960
 bool Transfer(void* data, unsigned long size);   // 0x00C31B30
 bool TransferSize(unsigned long* value);         // 0x00C31B50
 bool TransferLong(long* value);                  // 0x00C31B60
 bool TransferShort(unsigned short* value);       // 0x00C31B70
 bool TransferFloat(float* value);                // 0x00C31B80
 bool TransferString(class CString& text);        // 0x00C31B90
 unsigned char TransferVersion(unsigned long version);   // 0x00C31D40
#endif
'''); w('inc/engine/PKSerialiseCParser.h',t)
t=rd(H+'include/libpk/PKCAutoDeleteArray.h')
t=sub(t,'            delete Data;                           // retail calls the scalar operator delete 0x00BFE9BC\n','''#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
            delete[] Data;                         // the unsigned long array: operator delete[] 0x00BFEB1C (0x00C3B6B0)
#else
            delete Data;                           // retail calls the scalar operator delete 0x00BFE9BC
#endif
''')
t=sub(t,'    T* Data;','''#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
    void Resize(unsigned long count);              // 0x00C31810 for unsigned long
    T& operator[](unsigned long index);            // 0x00C2EBC0 for unsigned long: checks the range
#endif
    T* Data;'''); w('inc/libpk/PKCAutoDeleteArray.h',t)
t=rd(L+'pkl/inc/libpk/CBankProcessor.h')
a='class PKSerialiseCParser {public:void* Reader;void* Writer;bool IsReading();bool TransferSize(unsigned long*);}; // 0x00C31960, 0x00C31B50\n'
t=sub(t,a,'#ifdef FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER\n#include "engine/PKSerialiseCParser.h"\n#else\n'+a+'#endif\n')
a=t[t.index(' unsigned long m_number,m_sample,unused;\n'):t.index(' int frequencyDivisor;\n')+len(' int frequencyDivisor;\n')]
t=sub(t,a,'''#ifdef FABLE_RETAIL_SDRIVERRECORD_NAME    // the fields as 0x00C3B970 transfers them
 unsigned long m_number,m_sample;
 CString m_name;                                                      // +0x08: a string (0x00C3BAF0, 0x00C3B960, 0x00C3B970)
 unsigned short driverGroup,group;
 unsigned long priority;
 long loopCount;
 unsigned short pitchSendFaders,gainSendFaders,gain,pitch;
 unsigned short flagWord;                                             // +0x20: the byte `flags` and the one after it
 unsigned short pitchVar;
 float minDist,maxDist;
 long frequencyDivisor;
#else
'''+a+'#endif\n')
t=sub(t,'struct CEventRecord {CString m_name;unsigned long* m_pValues;unsigned long m_valueCount; // 0x0C bytes: copy ctor 0x00C3B710\n','''#ifdef FABLE_RETAIL_CEVENTRECORD_ARRAY
#include "libpk/PKCAutoDeleteArray.h"
struct CEventRecord {CString m_name;PKCAutoDeleteArray<unsigned long> m_values; // the same 0x0C bytes
#else
struct CEventRecord {CString m_name;unsigned long* m_pValues;unsigned long m_valueCount; // 0x0C bytes: copy ctor 0x00C3B710
#endif
'''); w('inc/libpk/CBankProcessor.h',t)
t=rd(L+'pkl/inc/libpk/CBankRecordLists.h')
t=sub(t,'    typename CRecordListClass<T>::List m_list;','''#ifdef FABLE_RETAIL_CRECORDLIST_TRANSFER
    bool Transfer(PKSerialiseCParser* archive);             // 0x00C2F7D0 0x00C2FA20 0x00C2FC70
#endif
    typename CRecordListClass<T>::List m_list;'''); w('inc/libpk/CBankRecordLists.h',t)
K=[('SSampleHeader','CSampleHeader','sample','00c2f7d0','00c2ee20','00c2ed90','00c2f3b0','00c2f3c0','00c2f440','012B4964','012B497C','00c2f030','00c2f070','00c2ef90','00c3b930','00c3b840','00c3b850','0x20'),
   ('SDriverRecord','CDriverRecord','driver','00c2fa20','00c2ee40','00c2edc0','00c2f3e0','00c2f3f0','00c2f460','012B496C','012B4984','00c2f150','00c2f190','00c2efc0','00c3baf0','00c3b960','00c3b970','0x30'),
   ('CEventRecord','CEventRecord','event','00c2fc70','00c2ee60','00c2edf0','00c2f410','00c2f420','00c2f480','012B4974','012B498C','00c2f270','00c2f2b0','00c2eff0','00c3b690','00c3b6b0','00c3b7a0','0x0C')]
X=lambda a:'0x'+a.upper()
h='''#ifndef FABLE_LIBPK_CBANKRECORDVISITORS_H
#define FABLE_LIBPK_CBANKRECORDVISITORS_H
// The three visitors with which a bank's record lists write their records through a PKSerialiseCParser, each with an abstract base of its own.
// Descriptive names (libpk has no PDB and no RTTI); each class is told by the class table that its constructor or its destructor stores.
// Class tables have two slots: Visit, the deleting destructor. The destructors of the writers are defined in the file of the Transfer that builds the visitor.
struct PKSerialiseCParser;
struct SSampleHeader;
struct SDriverRecord;
struct CEventRecord;
'''
for r,c,n,tr,ct,vi,dt,dd,bd,bt,wt,*_ in K:
    h+=f'''
class {c}Visitor {{                            // table 0x{bt}: 0 pure, 1 the deleting destructor {X(bd)}
public:
    {c}Visitor() {{ }}
    virtual void Visit({r}* record) = 0;
    virtual ~{c}Visitor() {{ }}
}};
class {c}Writer : public {c}Visitor {{     // table 0x{wt}
public:
    {c}Writer(PKSerialiseCParser* archive);   // {X(ct)}
    virtual void Visit({r}* record);       // {X(vi)}
    virtual ~{c}Writer();                     // {X(dt)}
    PKSerialiseCParser* Archive;                  // +0x04
    unsigned long Failures;                       // +0x08
}};
'''
w('inc/libpk/CBankRecordVisitors.h',h+'#endif\n')
SW='''#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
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
'''
def rel(a): return os.path.basename(glob.glob(H+f'src/compiled/00/c?/*_{a}.cpp')[0])
ID='// Identity: descriptive; this part of libpk has no PDB and no RTTI.'
M='bool PKSerialiseCParser::'
for r,c,n,tr,ct,vi,dt,dd,bd,bt,wt,ad,re_,sd,rc,rd_,se,sz in K:
    w(f'src/{tr}.cpp',f'''// CRecordList<{r}>::Transfer(PKSerialiseCParser* archive) -- reads the {n} records of a bank into the list, or sends the list's records through a writer
// Leaf: ?Transfer@?$CRecordList@U{r}@@@@QAE_NPAUPKSerialiseCParser@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ {X(tr)}, 410 bytes, thiscall, `ret 4`, EH-framed.
{ID} CBankData::Transfer 0x00C2EE80 calls the three lists one after the other; the class of the
//   list is the one of its constructor (libpk/CBankRecordLists.h). The record is {r}, {sz} bytes: constructor {X(rc)}, destructor {X(rd_)}, Serialise {X(se)}.
{SW}#define FABLE_RETAIL_CRECORDLIST_TRANSFER
#include <new>
#include "libpk/CBankRecordLists.h"
#include "libpk/CBankRecordVisitors.h"
#include "libpk/PKCAutoDelete.h"

{c}Writer::~{c}Writer()       // {X(dt)}
{{
}}

template<> bool CRecordList<{r}>::Transfer(PKSerialiseCParser* archive)
{{
    if (archive->IsReading()) {{
        unsigned long count;
        if (!archive->TransferSize(&count))
            return false;
        m_list.MorphToArray();
        m_list.Reserve(count);
        while (count) {{
            PKCAutoDelete<{r}> item(new {r});
            if (!item->Serialise(*archive))
                return false;
            m_list.Add(item.Release());
            --count;
        }}
        return true;
    }} else {{
        unsigned long count = m_list.GetCount();
        if (!archive->TransferSize(&count))
            return false;
        {c}Writer writer(archive);
        m_list.ForEach(&writer);
        return writer.Failures == 0;
    }}
}}
''')
    w(f'src/{ct}.cpp',f'''// {c}Writer::{c}Writer(PKSerialiseCParser* archive) -- a visitor that writes the {n} records of a bank
// Leaf: ??0{c}Writer@@QAE@PAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ {X(ct)}; stores the class table 0x{wt}. Called by CRecordList<{r}>::Transfer {X(tr)}.
{ID}
#include "libpk/CBankRecordVisitors.h"

{c}Writer::{c}Writer(PKSerialiseCParser* archive)
    : Archive(archive), Failures(0)
{{
}}
''')
    w(f'src/{vi}.cpp',f'''// {c}Writer::Visit({r}* record) -- writes one record, unless an earlier one has failed
// Leaf: ?Visit@{c}Writer@@UAEXPAU{r}@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ {X(vi)}; slot 0 of the class table 0x{wt}.
{ID} The record is written by its Serialise {X(se)}.
{SW}#include "libpk/CBankProcessor.h"
#include "libpk/CBankRecordVisitors.h"

void {c}Writer::Visit({r}* record)
{{
    if (!Failures) {{
        if (!record->Serialise(*Archive))
            ++Failures;
    }}
}}
''')
    w(f'src/{dt}.cpp',f'''// {c}Writer::~{c}Writer() -- nothing to release: the store of the base's class table 0x{bt} is left. Written by the file of the Transfer that builds the writer
// Leaf: ??1{c}Writer@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ {X(dt)}, 7 bytes. Called by the deleting destructor {X(dd)}.
#include "../src/compiled/00/c2/{rel(tr)}"
''')
    w(f'src/{dd}.cpp',f'''// {c}Writer::`scalar deleting destructor' -- slot 1 of the class table 0x{wt}; written by the file of the constructor {X(ct)}
// Leaf: ??_G{c}Writer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ {X(dd)}, 30 bytes; calls the destructor {X(dt)}.
#include "../src/compiled/00/c2/{rel(ct)}"
''')
    w(f'src/{bd}.cpp',f'''// {c}Visitor::`scalar deleting destructor' -- slot 1 of the class table 0x{bt}; written by the file of the constructor {X(ct)}
// Leaf: ??_G{c}Visitor@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ {X(bd)}, 31 bytes; the inline destructor of the base is expanded.
#include "../src/compiled/00/c2/{rel(ct)}"
''')
    w(f'src/{ad}.cpp',f'''// PKCAutoDelete<{r}>::~PKCAutoDelete() -- deletes the record that it still owns
// Leaf: ??1?$PKCAutoDelete@U{r}@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ {X(ad)}.
{ID}
{SW}#include <new>
#include "libpk/CBankProcessor.h"
#include "libpk/PKCAutoDelete.h"
template PKCAutoDelete<{r}>::~PKCAutoDelete();
''')
    w(f'src/{re_}.cpp',f'''// PKCAutoDelete<{r}>::Release() -- hands the record over; logs "Shouls have checked first..." when there is none
// Leaf: ?Release@?$PKCAutoDelete@U{r}@@@@QAEPAU{r}@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ {X(re_)}. Called by CRecordList<{r}>::Transfer {X(tr)}.
{ID} The trace string names PKCAutoDelete.h, line 42.
{SW}#include <new>
#include "libpk/CBankProcessor.h"
#include "libpk/PKCAutoDelete.h"
template {r}* PKCAutoDelete<{r}>::Release();
''')
    w(f'src/{sd}.cpp',f'''// {r}::`scalar deleting destructor'
// Leaf: ??_G{r}@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ {X(sd)}, 30 bytes; calls the destructor {X(rd_)}. Nothing refers to it.
{ID}
{SW}#include "libpk/CBankProcessor.h"
namespace {{   // Fidelity: scaffolding, not retail
void DeleteOne({r}* record) {{ delete record; }}
}}
''')
B={'SSampleHeader':'    : m_number(0), m_length(0), m_dataOffset(0), m_channels(0), m_formatTag(0), m_sampleRate(0), m_loopStart(0), m_loopEnd(0)\n',
'SDriverRecord':'''    : m_number(0), m_sample(0), driverGroup(0), group(0), priority(0), loopCount(0), pitchSendFaders(0), gainSendFaders(0),
      gain(0), pitch(0), flagWord(0), pitchVar(0), minDist(0), maxDist(0), frequencyDivisor(0)
''','CEventRecord':''}
S_={'SSampleHeader':'''    return parser.TransferSize(&m_number) && parser.TransferString(m_fileName) && parser.TransferSize(&m_length)
        && parser.TransferSize(&m_dataOffset) && parser.TransferShort(&m_channels) && parser.TransferShort(&m_formatTag)
        && parser.TransferSize(&m_sampleRate) && parser.TransferLong(&m_loopStart) && parser.TransferLong(&m_loopEnd);
''','CEventRecord':'''    if (!parser.TransferString(m_name))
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
''','SDriverRecord':'''    return parser.TransferSize(&m_number) && parser.TransferSize(&m_sample) && parser.TransferString(m_name)
        && parser.TransferShort(&driverGroup) && parser.TransferShort(&group) && parser.TransferSize(&priority)
        && parser.TransferLong(&loopCount) && parser.TransferShort(&pitchSendFaders) && parser.TransferShort(&gainSendFaders)
        && parser.TransferShort(&gain) && parser.TransferShort(&pitch) && parser.TransferShort(&pitchVar)
        && parser.TransferShort(&flagWord) && parser.TransferFloat(&minDist) && parser.TransferFloat(&maxDist)
        && parser.TransferLong(&frequencyDivisor);
'''}
for k in K:
    r,n=k[0],k[2]; rc,rd_,se=k[14:17]
    w(f'src/{rc}.cpp',f'''// {r}::{r}() -- an empty {n} record: every number 0, the string empty
// Leaf: ??0{r}@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ {X(rc)}. Called by CRecordList<{r}>::Transfer {X(k[3])}.
{ID} The record is the one of libpk/CBankProcessor.h.
{SW}#include "libpk/CBankProcessor.h"

{r}::{r}()
{B[r]}{{
}}
''')
    w(f'src/{rd_}.cpp',f'''// {r}::~{r}() -- releases {'the values, then the name' if r=='CEventRecord' else 'the string'}
// Leaf: ??1{r}@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ {X(rd_)}.
{ID} The record is the one of libpk/CBankProcessor.h.
{SW}#include "libpk/CBankProcessor.h"

{r}::~{r}()
{{
}}
''')
    w(f'src/{se}.cpp',f'''// {r}::Serialise(PKSerialiseCParser& parser) -- reads or writes the fields of the record, one after the other
// Leaf: ?Serialise@{r}@@QAE_NAAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ {X(se)}. Called by the record list's Transfer {X(k[3])} and the writer's Visit {X(k[5])}.
{ID} The record is the one of libpk/CBankProcessor.h.
{SW}#include "libpk/CBankProcessor.h"

bool {r}::Serialise(PKSerialiseCParser& parser)
{{
{S_[r]}}}
''')
