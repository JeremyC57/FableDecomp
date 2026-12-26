#ifndef FABLE_LIBPK_PKCBINARYDATAWRITERSTREAM_H
#define FABLE_LIBPK_PKCBINARYDATAWRITERSTREAM_H
// The write stream over the public LHA::CBinaryDataWriter that CSoundSystem::ExtractMetaData 0x00C09110 builds, and its interface. Class tables, two slots
// each: 0x012B1B40 (0x00C088B0, 0x00C09AE0) and the interface's 0x012B1AA0 (pure, 0x00C09860). Descriptive names: libpk has no PDB and no RTTI. The interface
// keeps the name under which 0x00C09110, 0x00C172F0 and 0x00C17260 are landed.
struct CRequest_00c09110 {
    virtual bool Write(void* data, unsigned int size) = 0;   // slot 0
    virtual ~CRequest_00c09110() {}                          // slot 1
};
struct PKCBinaryDataWriterStream : CRequest_00c09110 {
    PKCBinaryDataWriterStream(LHA::CBinaryDataWriter* writer);   // 0x00C08D20
    virtual bool Write(void* data, unsigned int size);       // slot 0; 0x00C088B0
    LHA::CBinaryDataWriter* m_pWriter;                       // +0x04
};
#endif
