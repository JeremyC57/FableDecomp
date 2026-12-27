// CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size) -- a read stream over a block of memory
// Leaf: ??0CMemoryDataInputStream@@QAE@PBXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00994930, 48 bytes.
// Name: Ego_r.pdb and FableWin.pdb ??0CMemoryDataInputStream@@QAE@PBXK@Z, lib_data_stream.obj (Release proc 63). The class table is
//   0x0123675C. The file also holds the two other constructors of the class, 0x00995EE0 (proc 97) and 0x00995F50 (proc 90), thin rows.
// TU: lib_data_stream.cpp, as 0x00993B50. The three constructors stand in a file of their own because every object that writes the
//   class table also holds the compiler-made deleting destructor: Fable.exe keeps the one of 0x00485420, which calls ~CDataStream
//   0x00993B10, while the file of 0x00993B50 sees the body of ~CDataStream and expands it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR
#define FABLE_RETAIL_CDATAINPUTSTREAM_OPENSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_CHARSTRING
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "fable_string.h"
#define FABLE_RETAIL_CDATASTREAM_CTOR
#include "engine/CMemoryDataInputStream.h"
#include "engine/CMemoryDataOutputStream.h"

// Functions of lib_data_stream.cpp that Fable.exe expands in the three constructors.
FABLE_FORCEINLINE CDataStream::CDataStream()   // 0x00993AF0
{
}

FABLE_FORCEINLINE CDataInputStream::CDataInputStream()                   // 0x00993B20
    : StreamPos(0), StreamSize(0), CurrentSourcePtr(0), SourceChunkStreamPos(0), SourceChunkBytesRemaining(0)
{
}

FABLE_FORCEINLINE CDataInputStream::CDataInputStream(const unsigned char* source, long size, long chunk_bytes_remaining)   // 0x00993B50
    : StreamPos(0), StreamSize(size), CurrentSourcePtr(source), SourceChunkStreamPos(0),
      SourceChunkBytesRemaining(chunk_bytes_remaining)
{
}

FABLE_FORCEINLINE void CDataInputStream::OpenStream(const unsigned char* source, long size, long chunk_bytes_remaining)
{
    StreamPos = 0;
    SourceChunkStreamPos = 0;
    CurrentSourcePtr = source;
    StreamSize = size;
    SourceChunkBytesRemaining = chunk_bytes_remaining;
}

FABLE_FORCEINLINE void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)   // 0x00994570
{
    OpenStream(static_cast<const unsigned char*>(source), size, size);
    StreamSource = static_cast<const unsigned char*>(source);
}

FABLE_FORCEINLINE unsigned long CMemoryDataOutputStream::GetLength() const   // 0x00994B40
{
    return Data.size();
}

FABLE_FORCEINLINE const void* CMemoryDataOutputStream::PeekData() const   // 0x00995E70
{
    return Data.GetAsCArray();
}

FABLE_FORCEINLINE void CMemoryDataInputStream::OpenStringSource(const CCharString& text)
{
    OpenMemorySource(text.GetAsCharArray(), text.GetLength());
}

CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size)
    : CDataInputStream(static_cast<const unsigned char*>(source), size, size), StreamSource(static_cast<const unsigned char*>(source))
{
}

// 0x00995F50 (proc 90)
CMemoryDataInputStream::CMemoryDataInputStream(const CCharString& text)
{
    OpenStringSource(text);
}

// 0x00995EE0 (proc 97)
CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& stream)
    : CDataInputStream(static_cast<const unsigned char*>(stream.PeekData()), stream.GetLength(), stream.GetLength()),
      StreamSource(static_cast<const unsigned char*>(stream.PeekData()))
{
}
