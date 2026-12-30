// CDataInputStream::ReadDateAndTime() -- read a CDateAndTime (long year, then four bytes and two words) from the stream and return it by value
// Leaf: ?ReadDateAndTime@CDataInputStream@@QAE?AVCDateAndTime@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00995770, length 629 bytes (+ int3 padding), `ret 4` (the hidden result pointer).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) @ 0x00993CA0 (landed) when the current source
//          chunk is short, CDateAndTime::CDateAndTime(long, ulong, ulong, ulong, ulong, ulong, ulong) @ 0x009E9A70.
// Layout: engine/CDataInputStream.h (StreamPos +4, CurrentSourcePtr +0x0c, SourceChunkBytesRemaining +0x14).
// Shape: seven inlined Read(buffer, size) calls of the landed ReadColour 0x009945E0 family (64-bit position range check,
//   intrinsic memcpy, `+=` bookkeeping); each byte/word field is read through an inline value reader into one shared
//   frame word and widened into its own unsigned long local; the result is constructed straight into the hidden pointer.
#define FABLE_RETAIL_CDATAINPUTSTREAM_READDATEANDTIME
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "fable_compiler.h"
#include "engine/CDataInputStream.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CDateAndTime { public:
    unsigned char _data[0x1c];
    CDateAndTime(long year, unsigned long month, unsigned long day, unsigned long hour, unsigned long minute,
                 unsigned long second, unsigned long milliseconds);   // 0x009E9A70
};


CDateAndTime CDataInputStream::ReadDateAndTime()
{
    long year = ReadType<long>();
    unsigned long month = ReadType<unsigned char>();
    unsigned long day = ReadType<unsigned char>();
    unsigned long hour = ReadType<unsigned char>();
    unsigned long minute = ReadType<unsigned char>();
    unsigned long second = ReadType<unsigned short>();
    unsigned long milliseconds = ReadType<unsigned short>();
    return CDateAndTime(year, month, day, hour, minute, second, milliseconds);
}