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
// TU: lib_data_stream.cpp (kit N1_DIS). This unit defines, in Ego_r / FableWin proc order, the lib_data_stream.obj functions whose bodies
//   depend on one another through inlining; every other one is an Option S thin row of this row (OPTION_S.tsv):
//     proc 1   CDataStream::CDataStream()                          0x00993AF0  ??0CDataStream@@IAE@XZ (protected, user-declared)
//     proc 2   CDataStream::~CDataStream()                         0x00993B10  ??1CDataStream@@UAE@XZ
//     proc 3   CDataInputStream::CDataInputStream()                0x00993B20  ??0CDataInputStream@@QAE@XZ (35 B; no size pragma)
//     proc 4   this row                                            0x00993B50
//     proc 87  CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream()   0x00995DC0 (44 B: CDataInputStream() inlined)
//     proc 88  CCompressedMemoryDataInputStream::~CCompressedMemoryDataInputStream()  0x00995DF0 (52 B)
//   (Release procs; Debug procs 1 / 3 / 4 / 6 / 99 / 101.) The pick-any deleting destructors the unit emits are the retail bodies of three
//   more thin rows: ??_GCDataStream@@UAEPAXI@Z 0x00996EA0, ??_GCDataInputStream@@UAEPAXI@Z 0x00996ED0 (both 36 B, ~CDataStream inlined) and
//   ??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z 0x00997240 (73 B, the destructor above inlined). CDataInputStream() reaches proc 87
//   inline only because both live in this TU: retail calls 0x00993B20 out of line from 8 other objects.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR
#define FABLE_RETAIL_CDATASTREAM_CTOR
#define FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_CTOR
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#include "engine/CCompressorZlib.h"
#include "engine/CCompressedMemoryDataInputStream.h"
void __cdecl operator delete[](void* block);                  // MSVCR71 import thunk 0x00BFEB1C (the lane <new> lacks it)

CDataStream::CDataStream()                                    // 0x00993AF0
{
}

CDataStream::~CDataStream()                                   // 0x00993B10
{
}

CDataInputStream::CDataInputStream()                          // 0x00993B20
    : StreamPos(0), StreamSize(0), CurrentSourcePtr(0), SourceChunkStreamPos(0), SourceChunkBytesRemaining(0)
{
}

CDataInputStream::CDataInputStream(const unsigned char* source, long size, long chunk_bytes_remaining)
    : StreamPos(0), StreamSize(size), CurrentSourcePtr(source), SourceChunkStreamPos(0),
      SourceChunkBytesRemaining(chunk_bytes_remaining)
{
}

// 0x00995DC0: the two scalars are stored before the vtable store; the scoped pointer's null store sinks below it (a member object).
CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream()
    : Buffer(0), BufferSize(0)
{
}

// 0x00995DF0: own vtable, delete[] the buffer under the explicit null test, the scoped pointer's inline checked_delete (null test, the
//   compressor's deleting destructor through vtable slot 0 with flag 1), then the inlined empty ~CDataInputStream / ~CDataStream (the
//   CDataStream vtable store) and the ~CBaseClassNonCopyable tail jump.
CCompressedMemoryDataInputStream::~CCompressedMemoryDataInputStream()
{
    if (Buffer != 0)
        delete[] Buffer;
}
