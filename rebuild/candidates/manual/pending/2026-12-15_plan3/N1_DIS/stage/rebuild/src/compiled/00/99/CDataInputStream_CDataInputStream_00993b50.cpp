// CDataInputStream::CDataInputStream(const unsigned char* source, long size, long chunk_bytes_remaining) -- CDataStream(), then the stream
//   positioned at the start of a memory source
// Leaf: ??0CDataInputStream@@QAE@PBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00993B50, length 47 bytes.
// Identity: Ego_r.pdb and FableWin.pdb ??0CDataInputStream@@QAE@PBEJJ@Z (lib_data_stream.obj Release proc 4, 49 bytes / Debug proc 6).
//   Kit N1_DIS respelt it from ??0CDataInputStream@@QAE@PAXJJ@Z, which came from a row-local model with no CDataStream base. Vtable
//   0x0129A6B0 = CDataInputStream (rtti-vtables.tsv).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, reached through CDataStream() 0x00993AF0, which is defined above and
//   inlined (its CDataStream vtable store is dead and dropped).
// Shape: the two zeroed positions share the `xor eax,eax` register; the three arguments are loaded into ecx/edx/eax before the vtable store
//   and written after it (the scheduler interleaves the copies). Layout from engine/CDataInputStream.h (PDB): StreamPos +4, StreamSize +8,
//   CurrentSourcePtr +0xc, SourceChunkStreamPos +0x10, SourceChunkBytesRemaining +0x14.
// TU: lib_data_stream.cpp. Its first function, the protected CDataStream() (0x00993AF0; Ego_r / FableWin ??0CDataStream@@IAE@XZ, proc 1 of
//   both), is defined here out of line ahead of this ctor, the order of the PDBs. 0x00993AF0 is an Option S thin row of this row (kit N1_DIS).
//   ~CDataStream (0x00993B10, proc 2) and CDataInputStream() (0x00993B20, proc 3) stay in their own rows.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR
#define FABLE_RETAIL_CDATASTREAM_CTOR
#include "engine/CDataInputStream.h"

CDataStream::CDataStream()                                    // 0x00993AF0
{
}

CDataInputStream::CDataInputStream(const unsigned char* source, long size, long chunk_bytes_remaining)
    : StreamPos(0), StreamSize(size), CurrentSourcePtr(source), SourceChunkStreamPos(0),
      SourceChunkBytesRemaining(chunk_bytes_remaining)
{
}
