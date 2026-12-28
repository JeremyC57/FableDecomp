// CMemoryDataInputStream::CMemoryDataInputStream(const CCharString& text) -- Retail: Fable.exe (TLC, VC7.1) function @ 0x00995F50, 85 bytes.
// Leaf: ??0CMemoryDataInputStream@@QAE@ABVCCharString@@@Z
// TU: lib_data_stream.cpp (host 0x00993B50); in a source of its own because of ??_GCMemoryDataInputStream 0x00485420, see below.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0; everything else is expanded.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_SOURCE_CTOR
#define FABLE_RETAIL_CDATASTREAM_CTOR
#define FABLE_RETAIL_CDATAINPUTSTREAM_OPENSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_CHARSTRING
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE
#include "fable_string.h"
#include "engine/CDataInputStream.h"

// The functions of lib_data_stream.cpp that this constructor expands, with the bodies of their own rows, inline so that this unit holds pick-any copies at most.
// Inline-budget: inline_depth(2) -- ??_GCMemoryDataInputStream 0x00485420 only: it calls ~CDataStream 0x00993B10 (at 0x00485423), while ??_GCDataStream 0x00996EA0
//   and ??_GCDataInputStream 0x00996ED0 expand it. Without the control this unit's copy expands it too (36 bytes for 30).
#ifdef _MSC_VER
#pragma inline_depth(2)
#endif
inline CDataStream::CDataStream()                             // 0x00993AF0
{
}

inline CDataStream::~CDataStream()                            // 0x00993B10
{
}

inline CDataInputStream::CDataInputStream()                   // 0x00993B20
    : StreamPos(0), StreamSize(0), CurrentSourcePtr(0), SourceChunkStreamPos(0), SourceChunkBytesRemaining(0)
{
}

inline CDataInputStream::CDataInputStream(const unsigned char* source, long size, long chunk_bytes_remaining)   // 0x00993B50
    : StreamPos(0), StreamSize(size), CurrentSourcePtr(source), SourceChunkStreamPos(0),
      SourceChunkBytesRemaining(chunk_bytes_remaining)
{
}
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

inline void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)   // 0x00994570
{
    OpenStream(static_cast<const unsigned char*>(source), size, size);
    StreamSource = static_cast<const unsigned char*>(source);
}

// proc 89: expanded here, Fable.exe keeps no copy.
inline void CMemoryDataInputStream::OpenStringSource(const CCharString& text)
{
    OpenMemorySource(text.GetAsCharArray(), text.GetLength());
}

CMemoryDataInputStream::CMemoryDataInputStream(const CCharString& text)
{
    OpenStringSource(text);
}
