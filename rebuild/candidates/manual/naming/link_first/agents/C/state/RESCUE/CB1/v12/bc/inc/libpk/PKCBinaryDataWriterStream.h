#ifndef FABLE_LIBPK_PKCBINARYDATAWRITERSTREAM_H
#define FABLE_LIBPK_PKCBINARYDATAWRITERSTREAM_H
// The write stream over the public LHA::CBinaryDataWriter that CSoundSystem::ExtractMetaData 0x00C09110 builds, and its interface. Class tables, two slots
// each: 0x012B1B40 (0x00C088B0, 0x00C09AE0) and the interface's 0x012B1AA0 (pure, 0x00C09860). Descriptive names: libpk has no PDB and no RTTI. The interface
// is the writer that PKSerialiseCParser keeps (0x00C31990) and ValidateWriter 0x00C31A70 returns.
class PKSerialiseCWriter { public:
    virtual bool Write(void* data, unsigned int size) = 0;   // slot 0
    virtual ~PKSerialiseCWriter() {}                          // slot 1
};
struct PKCBinaryDataWriterStream : PKSerialiseCWriter {
    PKCBinaryDataWriterStream(LHA::CBinaryDataWriter* writer);   // 0x00C08D20
    virtual bool Write(void* data, unsigned int size);       // slot 0; 0x00C088B0
    LHA::CBinaryDataWriter* m_pWriter;                       // +0x04
};
#endif
