// CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& stream) -- Retail: Fable.exe (TLC, VC7.1) function @ 0x00995EE0, 110 bytes.
// Leaf: ??0CMemoryDataInputStream@@QAE@ABVCMemoryDataOutputStream@@@Z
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
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_CTOR
#define FABLE_RETAIL_CMEMORYDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READSTRING
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "fable_string.h"
#include "engine/CDataInputStream.h"
#include "engine/CMemoryDataOutputStream.h"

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

inline unsigned long CMemoryDataOutputStream::GetLength() const         // 0x00994B40
{
    return Data.size();
}

inline const void* CMemoryDataOutputStream::PeekData() const            // 0x00995E70: the first element, or the array object itself while it is empty
{
    return Data.GetAsCArray();
}

CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& stream)
    : CDataInputStream(static_cast<const unsigned char*>(stream.PeekData()), stream.GetLength(), stream.GetLength()),
      StreamSource(static_cast<const unsigned char*>(stream.PeekData()))
{
}
