import os
exec(open(os.environ['L']+'/v12/rv/gen.py').read())
# headers
t=open(D+'inc/libpk/CBankProcessor.h').read()
a=t.index('struct CBankData {'); b=t.index('CBankRecordList<CEventRecord>m_events;};\n',a)+len('CBankRecordList<CEventRecord>m_events;};\n')
t=t[:a]+'#ifdef FABLE_RETAIL_CBANKDATA_RECORD_LISTS   // defined in libpk/CBankRecordLists.h, over the list classes of the constructors\nstruct CBankData;\n#else\n'+t[a:b]+'#endif\n'+t[b:]
open(D+'inc/libpk/CBankProcessor.h','w').write(t)
t=open(D+'inc/libpk/CBankRecordLists.h').read()
t=sub(t,'\n#endif // FABLE_LIBPK_CBANKRECORDLISTS_H','''
#ifdef FABLE_RETAIL_CBANKDATA_RECORD_LISTS
struct CBankData {                                          // 0x30 bytes
    CRecordList<SSampleHeader> m_samples;                   // +0x00
    CRecordList<SDriverRecord> m_drivers;                   // +0x10
    CRecordList<CEventRecord>  m_events;                    // +0x20
    CBankData();                                            // 0x00C2EED0
    ~CBankData();                                           // 0x00C2EF30
    bool Transfer(PKSerialiseCParser& parser);              // 0x00C2EE80
};
FABLE_STATIC_ASSERT_AT(200, sizeof(CBankData) == 0x30);
#endif

#endif // FABLE_LIBPK_CBANKRECORDLISTS_H'''); open(D+'inc/libpk/CBankRecordLists.h','w').write(t)
w('src/00c2ee80.cpp',f'''// CBankData::Transfer(PKSerialiseCParser& parser) -- reads or writes the version (1) and the three record lists of a bank, and stops at the first that fails
// Leaf: ?Transfer@CBankData@@QAE_NAAUPKSerialiseCParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EE80, 76 bytes. Called at 0x00C17837 (writing) and 0x00C17A38 (reading: PKSerialiseLoad<CBankData>, which has this name for it).
{ID} The lists stand at +0x00, +0x10 and +0x20, where the constructor 0x00C2EED0 builds them.
{SW}#define FABLE_RETAIL_CRECORDLIST_TRANSFER
#define FABLE_RETAIL_CBANKDATA_RECORD_LISTS
#include "libpk/CBankRecordLists.h"

bool CBankData::Transfer(PKSerialiseCParser& parser)
{{
    return parser.TransferVersion(1) && m_samples.Transfer(&parser) && m_drivers.Transfer(&parser) && m_events.Transfer(&parser);
}}
''')
for a,m,ty,n,mt in (('00c31b60','TransferLong','long',4,'J'),('00c31b70','TransferShort','unsigned short',2,'G'),('00c31b80','TransferFloat','float',4,'M')):
    w(f'src/{a}.cpp',f'''// PKSerialiseCParser::{m}({ty}* value) -- reads or writes the {n} bytes of the value
// Leaf: ?{m}@PKSerialiseCParser@@QAE_NPA{mt}@Z
// Retail: Fable.exe (TLC, VC7.1) function @ {X(a)}, 15 bytes.
{ID} The class is that of its callee Transfer 0x00C31B30 (its trace strings name PKSerialiseCParser.cpp); the
//   method is named after what the callers 0x00C3B850 and 0x00C3B970 pass, as TransferSize 0x00C31B50 is.
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#include "engine/PKSerialiseCParser.h"

bool PKSerialiseCParser::{m}({ty}* value)
{{
    return Transfer(value, {n});
}}
''')
NW='''void* __cdecl operator new[](unsigned int size);   // 0x00BFEB22
void __cdecl operator delete[](void* block);       // 0x00BFEB1C
'''
CS='''#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#include "engine/CString.h"
#include "libpk/PKCAutoDeleteArray.h"
'''
w('src/00c31810.cpp',f'''// PKCAutoDeleteArray<unsigned long>::Resize(unsigned long count) -- a block of the new size with the elements that fit; count 0 frees the block
// Leaf: ?Resize@?$PKCAutoDeleteArray@K@@QAEXK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C31810, 325 bytes, EH-framed.
{ID} The trace string names PKCAutoDeleteArray.h, line 57; the elements are the values of
//   a CEventRecord (0x00C3B710, 0x00C3B7A0). The unsigned short twin is 0x00C169D0.
{NW}{CS}
template <class T> void PKCAutoDeleteArray<T>::Resize(unsigned long count)
{{
    if (count == Count)
        return;
    if (count == 0) {{
        if (Count) {{
            operator delete[](Data);
            Data = 0;
        }}
        Count = 0;
        return;
    }}
    T* block = (T*)operator new[](count * sizeof(T));
    if (!block) {{
        {{
            CString line;
            line << "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDeleteArray.h" << "(" << 57L << ") : " << "EMEM" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }}
        CDebugBreak();
    }}
    unsigned long keep = count;
    if (Count < count)
        keep = Count;
    if (keep != 0) {{
        for (unsigned long i = 0; i < keep; ++i)
            block[i] = Data[i];
    }}
    if (Data)
        operator delete[](Data);
    Data = block;
    Count = count;
}}
template void PKCAutoDeleteArray<unsigned long>::Resize(unsigned long count);
''')
w('src/00c2ebc0.cpp',f'''// PKCAutoDeleteArray<unsigned long>::operator[](unsigned long index) -- the element; an index that is not below the count is logged first
// Leaf: ??A?$PKCAutoDeleteArray@K@@QAEAAKK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2EBC0, 241 bytes, EH-framed.
{ID} The trace string names PKCAutoDeleteArray.h, line 77. CBankProcessor::AddEventTrigger
//   0x00C2E7A0 has this name for it. The unsigned short twin is 0x00C16B10.
{CS}
template <class T> T& PKCAutoDeleteArray<T>::operator[](unsigned long index)
{{
    if (!(index < Count)) {{
        {{
            CString line;
            line << "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDeleteArray.h" << "(" << 77L << ") : " << "Index " << index << " is out of range (" << Count << ")" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }}
        CDebugBreak();
    }}
    return Data[index];
}}
template unsigned long& PKCAutoDeleteArray<unsigned long>::operator[](unsigned long index);
''')
w('src/00c3b710.cpp',f'''// CEventRecord::CEventRecord(const CEventRecord& other) -- copies the name, then the values one by one
// Leaf: ??0CEventRecord@@QAE@ABU0@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3B710, 140 bytes, EH-framed. Called by CBankProcessor::AddSubEvent 0x00C2E960.
{ID} The record is the one of libpk/CBankProcessor.h.
#define FABLE_RETAIL_CBANKPROCESSOR_ADDEVENT
{SW}#include "libpk/CBankProcessor.h"

CEventRecord::CEventRecord(const CEventRecord& other)
    : m_name(other.m_name)
{{
    m_values.Resize(other.m_values.Count);
    for (unsigned long i = 0; i < m_values.Count; ++i)
        m_values[i] = const_cast<PKCAutoDeleteArray<unsigned long>&>(other.m_values)[i];
}}
''')
p=D+'src/00c3b6b0.cpp'; t=open(p).read(); t=t.replace('#define FABLE_RETAIL_BANK_LOAD','void __cdecl operator delete[](void* block);       // 0x00BFEB1C\n#define FABLE_RETAIL_BANK_LOAD',1); t=t.replace('// Retail:','// Flags: /EHsc\n// Retail:',1); open(p,'w').write(t)
import re
t=open(D+'inc/libpk/CBankProcessor.h').read()
ls=[l for l in t.split('\n') if 'STATIC_ASSERT' in l and 'CBankData' in l]
for l in ls: t=sub(t,l+'\n','#ifndef FABLE_RETAIL_CBANKDATA_RECORD_LISTS\n'+l+'\n#endif\n')
open(D+'inc/libpk/CBankProcessor.h','w').write(t)
