#ifndef FABLE_LIBPK_PKSERIALISECPARSER_H
#define FABLE_LIBPK_PKSERIALISECPARSER_H
// libpk's serialise parser. The trace strings of 0x00C319B0, 0x00C31A70 and 0x00C31B90 name .\PKSerialiseCParser.cpp, and libpk names a class after its
// file (descriptive; libpk is in no PDB name set and has no RTTI). It holds a reader or a writer, and the other one is null. Declarations only.
class CString;
class PKSerialiseCParser {
public:
    void* Reader;                                           // +0x00
    void* Writer;                                           // +0x04
    bool IsReading();                                       // 0x00C31960
    bool TransferSize(unsigned long*);                      // 0x00C31B50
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
