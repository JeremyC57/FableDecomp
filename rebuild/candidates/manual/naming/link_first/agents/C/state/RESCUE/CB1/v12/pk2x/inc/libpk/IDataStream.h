#ifndef FABLE_LIBPK_IDATASTREAM_H
#define FABLE_LIBPK_IDATASTREAM_H
// The audio library's interface for reading a block of bytes, and its stream over a block of memory. Descriptive names (libpk has no PDB and
// no RTTI). Both destructors are defined in the file of the constructor 0x00C31F60, which writes both class tables.
struct IDataStream {                                         // table 0x012B4E00: 0 pure, 1 the deleting destructor 0x00C31E90
    virtual bool Read(void* dest, unsigned long size) = 0;
    virtual ~IDataStream();                                  // 0x00C31E80
};
struct IRemoteSource;
struct CMemoryStream : IDataStream {                         // table 0x012B4E08: 0 Read, 1 the deleting destructor 0x00C32040
    char*         m_pBuffer;                                 // +0x04
    char*         m_pCursor;                                 // +0x08
    unsigned long m_remaining;                               // +0x0C
    CMemoryStream(IRemoteSource* source);                    // 0x00C31F60
    virtual bool Read(void* dest, unsigned long size);       // 0x00C31EB0
    virtual ~CMemoryStream();                                // 0x00C31F00
};
#endif
