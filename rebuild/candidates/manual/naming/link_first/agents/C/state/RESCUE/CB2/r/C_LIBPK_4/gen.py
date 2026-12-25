R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_LIBPK_4/'
import re
open(R+'inc/libpk/PKSerialiseCParser.h','w').write('''#ifndef FABLE_LIBPK_PKSERIALISECPARSER_H
#define FABLE_LIBPK_PKSERIALISECPARSER_H
// libpk's serialise parser. The trace strings of 0x00C319B0, 0x00C31A70 and 0x00C31B90 name .\\PKSerialiseCParser.cpp, and libpk names a class after its
// file (descriptive; libpk is in no PDB name set and has no RTTI). It holds a reader or a writer, and the other one is null. Declarations only.
class CString;
class PKSerialiseCParser {
public:
    void* Reader;                                           // +0x00
    void* Writer;                                           // +0x04
    bool IsReading();                                       // 0x00C31960
    bool TransferSize(unsigned long*);                      // 0x00C31B50
    struct SWriterTag;
    bool Transfer(void* data, unsigned long size);          // 0x00C31B30
    bool TransferLong(long* value);                         // 0x00C31B60
    bool TransferShort(unsigned short* value);              // 0x00C31B70
    bool TransferFloat(float* value);                       // 0x00C31B80
    bool TransferString(CString& data);                     // 0x00C31B90
    unsigned char TransferVersion(unsigned long version);   // 0x00C31D40
    explicit PKSerialiseCParser(struct IDataStream* reader);     // 0x00C31970
    explicit PKSerialiseCParser(struct CRequest_00c09110* writer);   // 0x00C31990 (the writer class of libpk/CSoundSystemOwner.h)
};
#endif
'''.replace("    struct SWriterTag;\n",""))
p=R+'inc/libpk/CBankProcessor.h'; import subprocess
t=subprocess.run(['git','-C','/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g','show','origin/FullDecomp-C:rebuild/include/libpk/CBankProcessor.h'],capture_output=True,text=True).stdout
o='class PKSerialiseCParser {public:void* Reader;void* Writer;bool IsReading();bool TransferSize(unsigned long*);}; // 0x00C31960, 0x00C31B50\n'; assert o in t
t=t.replace(o,'#ifdef FABLE_RETAIL_PKSERIALISECPARSER_FULL\n#include "libpk/PKSerialiseCParser.h"   // opt-in (C_LIBPK_4): the class with all its members\n#else\n'+o+'#endif\n')
o='struct CEventRecord {CString m_name;unsigned long* m_pValues;unsigned long m_valueCount; // 0x0C bytes: copy ctor 0x00C3B710\n'; assert o in t
t=t.replace(o,'''#ifdef FABLE_RETAIL_CEVENTRECORD_VALUES
#include "libpk/PKCAutoDeleteArray.h"
struct CEventRecord {CString m_name;PKCAutoDeleteArray<unsigned long> m_values; // opt-in (C_LIBPK_4): the array under its class, same 0x0C bytes
#else
'''+o+'#endif\n')
a=' unsigned long m_number,m_sample,unused;\n'; z=' int frequencyDivisor;\n'; assert t.count(a)==1 and t.count(z)==1
t=t.replace(a,'''#ifdef FABLE_RETAIL_SDRIVERRECORD_NAME
 // Opt-in (C_LIBPK_4): the string at +0x08 and the half-word at +0x20 as Serialise 0x00C3B970 transfers them. Same layout.
 unsigned long m_number,m_sample;CString m_name;
 unsigned short driverGroup,group;
 unsigned long priority;
 long loopCount;
 unsigned short pitchSendFaders,gainSendFaders,gain,pitch;
 unsigned short flags,pitchVar;
 float minDist,maxDist;
 long frequencyDivisor;
#else
'''+a).replace(z,z+'#endif\n')
o=' bool Prepare();                                                     // 0x00C2ED50\n#endif\n'; assert t.count(o)==1
t=t.replace(o,o+'''#ifdef FABLE_RETAIL_CBANKDATA_TRANSFER
 bool Transfer(PKSerialiseCParser& parser);                          // opt-in (C_LIBPK_4): 0x00C2EE80
#endif
''')
open(p,'w').write(t)
p=R+'inc/libpk/PKCAutoDeleteArray.h'
t=subprocess.run(['git','-C','/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g','show','origin/FullDecomp-C:rebuild/include/libpk/PKCAutoDeleteArray.h'],capture_output=True,text=True).stdout
o='            delete Data;                           // retail calls the scalar operator delete 0x00BFE9BC\n'; assert o in t
t=t.replace(o,'''#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_VECTOR_DELETE
            delete[] Data;                         // opt-in (C_LIBPK_4): 0x00C3B6B0 calls operator delete[] 0x00BFEB1C
#else
'''+o+'#endif\n')
o='    T* Data;  '; assert o in t
t=t.replace(o,'''#ifdef FABLE_RETAIL_PKCAUTODELETEARRAY_ACCESS
    // Opt-in (C_LIBPK_4): the two members whose trace strings name this file, lines 57 and 77. Declarations only.
    void Resize(unsigned long count);              // unsigned long: 0x00C31810
    T& operator[](unsigned long index);            // unsigned long: 0x00C2EBC0
#endif
'''+o)
open(p,'w').write(t)
