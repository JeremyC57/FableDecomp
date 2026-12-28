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
// TU: lib_data_stream.cpp (kits N1_DIS, N1_RS). This unit defines, in Ego_r / FableWin proc order, the lib_data_stream.obj functions whose
//   bodies depend on one another through inlining; every other one is an Option S thin row of this row (OPTION_S.tsv):
//     proc 1   CDataStream::CDataStream()                          0x00993AF0  ??0CDataStream@@IAE@XZ (protected, user-declared)
//     proc 2   CDataStream::~CDataStream()                         0x00993B10  ??1CDataStream@@UAE@XZ
//     proc 3   CDataInputStream::CDataInputStream()                0x00993B20  ??0CDataInputStream@@QAE@XZ (35 B; no size pragma)
//     proc 4   this row                                            0x00993B50
//     proc 14  CDataOutputStream::CDataOutputStream()              0x00993E00  ??0CDataOutputStream@@QAE@XZ (33 B)
//     proc 16  CDataOutputStream::WriteUBYTE(unsigned char)        0x00993E50  ?WriteUBYTE@CDataOutputStream@@QAEXE@Z (15 B)
//     proc 47  CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile&, long)   0x009944A0 (90 B: CDataOutputStream() inlined)
//     proc 87  CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream()   0x00995DC0 (44 B: CDataInputStream() inlined)
//     proc 88  CCompressedMemoryDataInputStream::~CCompressedMemoryDataInputStream()  0x00995DF0 (52 B)
//     proc 92  CMemoryDataOutputStream::CMemoryDataOutputStream()  0x00996AF0  (53 B: CDataOutputStream() inlined)
//     proc 93  CMemoryDataOutputStream::~CMemoryDataOutputStream() 0x00996B30  (47 B)
//     proc 94  CMemoryDataOutputStream::PeekData() const           0x00995E70  (15 B)
//     proc 111 CDataInputStream::ReadString(unsigned long)         0x00996BE0  (219 B: procs 1, 14, 16, 92, 93 and 94 inlined)
//   (Ego_r Release procs; FableWin Debug procs 1 / 3 / 4 / 6 / 34 / 38 / 99 / 101 / 108 / 110 / 118 / 18: Debug lists ReadString
//   early, Release after the functions it inlines.) The pick-any deleting destructors the unit emits are the retail
//   bodies of six more thin rows: ??_GCDataStream@@UAEPAXI@Z 0x00996EA0, ??_GCDataInputStream@@UAEPAXI@Z 0x00996ED0 (both 36 B,
//   ~CDataStream inlined), ??_GCDataOutputStream@@UAEPAXI@Z 0x00996F00 (46 B, the implicit ~CDataOutputStream inlined),
//   ??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z 0x00997240 (73 B) and ??_GCMemoryDataOutputStream@@UAEPAXI@Z 0x009973C0 (68 B), each
//   with the destructor above inlined; and ??_GCBufferedFileDataOutputStream@@UAEPAXI@Z 0x009971E0 (30 B), which calls ~CBufferedFileDataOutputStream 0x009947A0. CDataInputStream() reaches proc 87 inline only because both live in this TU: retail calls
//   0x00993B20 out of line from 8 other objects. Likewise ReadString inlines procs 14 / 92 / 93 / 94 only because they live in this TU: retail calls
//   the memory stream's ctor, dtor and PeekData out of line from other objects (36 dtor callers, 44 PeekData callers).
//   CDataOutputStream's destructor is implicit (engine/CDataOutputStream.h FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR): Ego_r has no
//   ??1CDataOutputStream, and 0x00996BE0 / 0x00996B30 store no 0x0129A6E0 on destruction. Its one out-of-line body, 0x00996D80 (25 B, name in
//   FableWin.pdb and Ego_d.pdb), is a thin row of this file too.
//   Further functions of the same source file (kit C_STREAMTAB_1), in proc order: the constructors, destructors and deleting destructors of
//   CFileDataOutputStream (0x00994400, 0x00994430, 0x00996F30) and CFileDataInputStream (0x00994700, 0x00994780, 0x009971A0),
//   CMemoryDataInputStream::OpenMemorySource 0x00994570, CMemoryDataOutputStream::GetLength 0x00994B40,
//   the three constructors of CMemoryDataInputStream (0x00994930, 0x00995F50, 0x00995EE0) and
//   CCompressedMemoryDataInputStream (0x00996990, 0x00996A40).
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR
#define FABLE_RETAIL_CDATASTREAM_CTOR
#define FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_CTOR
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEUBYTE
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM_COPYTO
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM_OPENSTREAM
#define FABLE_RETAIL_CCOMPRESSEDMEMORYDATAINPUTSTREAM_OPENMEMORYSOURCE
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_INPUT
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_CHARSTRING
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CFILEDATAINPUTSTREAM
#define FABLE_RETAIL_FILE_DATA_OUTPUT_STREAM
#include "engine/CCompressorZlib.h"
#include "engine/CCompressedMemoryDataInputStream.h"
#include "engine/CMemoryDataOutputStream.h"
#include "engine/CFileDataInputStream.h"
#include "engine/CFileDataOutputStream.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_VIRTUAL_MODEL
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR
#include "engine/CBufferedFileDataOutputStream.h"
#include "engine/CAFile.h"
void __cdecl operator delete[](void* block);                  // MSVCR71 import thunk 0x00BFEB1C (the lane <new> lacks it)
void* __cdecl operator new[](unsigned int size);              // MSVCR71 import thunk 0x00BFEB22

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

// The copy of ??_GCMemoryDataInputStream@@UAEPAXI@Z Fable.exe keeps (0x00485420, 30 bytes) is one that calls ~CDataStream 0x00993B10, from a unit
// that only sees it declared. The class comes in here, after the functions that need ~CDataInputStream expanded.
// Inline-budget: inline_depth(1) -- ??_GCMemoryDataInputStream only: retail's kept copy calls ~CDataStream 0x00993B10 (0x00485423).
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
#include "engine/CMemoryDataInputStream.h"
#ifdef _MSC_VER
#pragma inline_depth()
#endif

// proc 11: expanded at every call, Fable.exe keeps no copy.
inline void CDataInputStream::OpenStream(const unsigned char* source, long size, long chunk_bytes_remaining)
{
    StreamPos = 0;
    SourceChunkStreamPos = 0;
    CurrentSourcePtr = source;
    StreamSize = size;
    SourceChunkBytesRemaining = chunk_bytes_remaining;
}

// 0x00993E00 (proc 14): CDataStream() inlined (its dead vtable store dropped), the own vtable, then NewLine through CCharString(const char*,
//   long = -1) on the "\r\n" literal 0x012397F8.
CDataOutputStream::CDataOutputStream()
    : NewLine("\r\n")
{
}

// 0x00993E50 (proc 16): the by-value byte written through the virtual Write (slot 4, +0x10).
void CDataOutputStream::WriteUBYTE(unsigned char value)
{
    Write(&value, 1);
}

// 0x00994400 (proc 41): CDataOutputStream() inlined.
CFileDataOutputStream::CFileDataOutputStream(CAFile& file)
    : File(&file)
{
}

// 0x00994430 (proc 42)
CFileDataOutputStream::~CFileDataOutputStream()
{
}

// 0x009944A0: CDataOutputStream() inlined, the own vtable 0x0129A710, then the members in declaration order. File and BufferSize are stored
//   before the allocation; the position of the file (CAFile::GetPosition, virtual slot 7) is asked once.
CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile& file, long bufferSize)
{
    File = &file;
    BufferSize = bufferSize;
    Buffer = new unsigned char[bufferSize];
    BufferDataSize = 0;
    DataStartFilePtr = 0;
    FileSize = file.GetPosition();
    FilePos = FileSize;
}

// 0x00994570 (proc 51)
void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)
{
    OpenStream(static_cast<const unsigned char*>(source), size, size);
    StreamSource = static_cast<const unsigned char*>(source);
}

// 0x00994700 (proc 58): the buffer is filled at the first read; the stream starts at the position of the file.
CFileDataInputStream::CFileDataInputStream(CAFile& file, unsigned long bufferSize)
    : File(&file)
{
    if (bufferSize > 0) {
        Buffer = new unsigned char[bufferSize];
        BufferSize = bufferSize;
        OpenStream(Buffer, file.GetLength(), 0);
        SetPosition(file.GetPosition());
    }
}

// 0x00994780 (proc 59)
CFileDataInputStream::~CFileDataInputStream()
{
    Close();
}

// 0x00994930 (proc 63)
CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size)
    : CDataInputStream(static_cast<const unsigned char*>(source), size, size), StreamSource(static_cast<const unsigned char*>(source))
{
}

// 0x00994B40 (proc 69)
unsigned long CMemoryDataOutputStream::GetLength() const
{
    return Data.size();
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

// proc 89: expanded in 0x00995F50, Fable.exe keeps no copy.
inline void CMemoryDataInputStream::OpenStringSource(const CCharString& text)
{
    OpenMemorySource(text.GetAsCharArray(), text.GetLength());
}

// 0x00995F50 (proc 90)
CMemoryDataInputStream::CMemoryDataInputStream(const CCharString& text)
{
    OpenStringSource(text);
}

// 0x00996AF0 (proc 92): CDataOutputStream() inlined, the own vtable, then the empty CArray<char> Data and CurrentPosition zeroed.
CMemoryDataOutputStream::CMemoryDataOutputStream()
    : CurrentPosition(0)
{
}

// 0x00996B30 (proc 93): own vtable, Data's STLport deallocation (free 0x00BFEA14), the implicit ~CDataOutputStream (~CCharString on
//   NewLine, no vtable store), the inline ~CDataStream (its vtable store) and the ~CBaseClassNonCopyable tail jump.
CMemoryDataOutputStream::~CMemoryDataOutputStream()
{
}

// 0x00995E70 (proc 94): CArray<char>::GetAsCArray() inlined: the first element, or the array object itself while it is empty.
const void* CMemoryDataOutputStream::PeekData() const
{
    return Data.GetAsCArray();
}

// 0x00995EE0 (proc 97)
CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& stream)
    : CDataInputStream(static_cast<const unsigned char*>(stream.PeekData()), stream.GetLength(), stream.GetLength()),
      StreamSource(static_cast<const unsigned char*>(stream.PeekData()))
{
}

// 0x00996990 (proc 98)
CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream(const void* source, unsigned long source_size, long buffer_size)
{
    Compressor.reset(new CCompressorZlib);
    Compressor->SetStreamInput(source, source_size);
    Buffer = new unsigned char[buffer_size];
    BufferSize = buffer_size;
    OpenStream(0, -1, 0);
}

// 0x00996A40 (proc 99)
void CCompressedMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long source_size, long buffer_size)
{
    if (!Compressor.get())
        Compressor.reset(new CCompressorZlib);
    if (Buffer && BufferSize != buffer_size) {
        delete[] Buffer;
        Buffer = 0;
    }
    if (!Buffer) {
        Buffer = new unsigned char[buffer_size];
        BufferSize = buffer_size;
    }
    Compressor->SetStreamInput(source, source_size);
    OpenStream(0, -1, 0);
}

// 0x00996BE0 (proc 111): the stack memory stream built and destroyed inline (procs 14 / 92 / 93), CopyTo 0x009964E0 (Ego_r proc 105
//   ?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z; the row-local model bound it as ReadWithChunking), the terminating zero
//   through the inlined WriteUBYTE (its by-value byte homed in the dead `length` slot), the inlined PeekData, and the result built as a
//   named local and copied out (no NRVO in VC7.1).
CCharString CDataInputStream::ReadString(unsigned long length)
{
    CMemoryDataOutputStream stream;
    CopyTo(stream, length);
    stream.WriteUBYTE(0);
    CCharString result((const char*)stream.PeekData());
    return result;
}
