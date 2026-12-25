// PKCBinaryDataWriterStream::Write(void*, unsigned int) -- hands the bytes to the public writer (its slot 0).
// Leaf: ?Write@PKCBinaryDataWriterStream@@UAE_NPAXI@Z
// Naming (R1, 2026-12-24): the self was ?Invoke@CVtable_012b1b40@@UAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C088B0, 7 bytes (`mov ecx,[ecx+4]; mov eax,[ecx]; jmp [eax]`), thiscall; slot 0 of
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
bool PKCBinaryDataWriterStream::Write(void* data, unsigned int size)
{
    return m_pWriter->Write(data, size);
}
