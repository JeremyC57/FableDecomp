// PKCBinaryDataWriterStream::PKCBinaryDataWriterStream(void*) -- keeps the public writer.
// Leaf: ??0PKCBinaryDataWriterStream@@QAE@PAX@Z
// Naming (R1, 2026-12-24): the self was ??0CVtable_012b1b40@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C08D20, oracle length 18 bytes.
struct IDataStream {                                   // table 0x012B1AA0
    virtual bool Write(void* data, unsigned int size) = 0;
    virtual ~IDataStream() { }
};
namespace LHA { class CBinaryDataWriter { public: virtual bool Write(void* data, unsigned int size) = 0; }; }   // PDB: engine/LHA_CSystem.h
struct PKCBinaryDataWriterStream : IDataStream {       // table 0x012B1B40; CSoundSystem::ExtractMetaData 0x00C09110 makes it for its writer
    PKCBinaryDataWriterStream(void* writer);
    virtual bool Write(void* data, unsigned int size); // 0x00C088B0
    virtual ~PKCBinaryDataWriterStream();              // 0x00C09AD0
    LHA::CBinaryDataWriter* m_pWriter;                 // +0x04
};
PKCBinaryDataWriterStream::PKCBinaryDataWriterStream(void* writer)
    : m_pWriter(static_cast<LHA::CBinaryDataWriter*>(writer))
{
}
