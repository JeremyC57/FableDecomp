// CBufferedFileDataOutputStream::Write(const void*, long) -- buffered write: oversize blocks go straight to the file, otherwise the bytes land in the write-back buffer (flushing first when the position falls outside it)
// Leaf: ?Write@CBufferedFileDataOutputStream@@UAEXPBXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00994870, 192 bytes (`ret 8`).
// Identity: Ego_r.pdb and FableWin.pdb, lib_data_stream.obj Release proc 62 / Debug proc 89; slot 4 of vtable 0x0129A710, its only reference.
// Callees: Flush 0x00994520 (thiscall, this already in ecx); CAFile::Write (slot 4, no process) and CAFile::SetPosition (slot 5).
// Layout: engine/CBufferedFileDataOutputStream.h (Ego_r.pdb, 0x24): File +8, Buffer +0xc, BufferSize +0x10,
//          BufferDataSize +0x14, DataStartFilePtr +0x18, FileSize +0x1c, FilePos +0x20.
// Shape: BufferSize is read once (esi). The direct path seeks to FilePos, writes, advances FilePos, grows
//          FileSize and seeks to the file end. The buffered path takes the buffer offset `FilePos - DataStartFilePtr`
//          (recomputed after a flush), copies with the inline memcpy (rep movsd/movsb), then grows BufferDataSize and FileSize.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_VIRTUAL_MODEL
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_FLUSH
#include <string.h>
#include "engine/CBufferedFileDataOutputStream.h"
#include "engine/CAFile.h"

void CBufferedFileDataOutputStream::Write(const void* data, long size)
{
    long bufferSize = BufferSize;
    if (size > bufferSize) {
        Flush();
        File->SetPosition(FilePos);
        File->Write(data, size, 0);
        FilePos += size;
        if (FileSize < FilePos)
            FileSize = FilePos;
        File->SetPosition(FileSize);
        return;
    }
    long offset = FilePos - DataStartFilePtr;
    if (FilePos < DataStartFilePtr || offset + size > bufferSize || offset > BufferDataSize) {
        Flush();
        offset = FilePos - DataStartFilePtr;
    }
    memcpy((unsigned char*)Buffer + offset, data, size);
    FilePos += size;
    if (BufferDataSize < offset + size)
        BufferDataSize = offset + size;
    if (FileSize < FilePos)
        FileSize = FilePos;
}