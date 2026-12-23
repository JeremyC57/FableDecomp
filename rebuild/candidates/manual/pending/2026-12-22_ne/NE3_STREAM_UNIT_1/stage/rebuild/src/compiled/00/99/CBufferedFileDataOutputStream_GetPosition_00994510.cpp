// CBufferedFileDataOutputStream::GetPosition() const -- the stream's position in the file
// Leaf: ?GetPosition@CBufferedFileDataOutputStream@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00994510, 4 bytes; slot 2 of vtable 0x0129A710, its only reference.
// Identity: Ego_r.pdb and FableWin.pdb, lib_data_stream.obj Release proc 49 (4 bytes) / Debug proc 87. On the shared class (kit NE3_STREAM_UNIT_1), as
//   SetPosition 0x00994500; was a free function on a byte pointer.
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_VIRTUAL_MODEL
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CBufferedFileDataOutputStream.h"

unsigned long CBufferedFileDataOutputStream::GetPosition() const
{
    return FilePos;
}
