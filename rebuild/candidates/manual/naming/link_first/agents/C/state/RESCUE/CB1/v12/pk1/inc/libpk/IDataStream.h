#ifndef FABLE_LIBPK_IDATASTREAM_H
#define FABLE_LIBPK_IDATASTREAM_H
// The audio library's interface for reading a block of bytes (class table 0x012B4E00, two slots: 0 pure, 1 the deleting destructor 0x00C31E90).
// Descriptive name (libpk has no PDB and no RTTI), as in the landed CMemoryStream rows 0x00C31F00 and 0x00C31F60.
struct IDataStream {
    virtual bool Read(void* dest, unsigned long size) = 0;   // slot 0
    virtual ~IDataStream();                         // 0x00C31E80                               // slot 1; written inline: this function alone is 0x00C31E80
};
#endif
