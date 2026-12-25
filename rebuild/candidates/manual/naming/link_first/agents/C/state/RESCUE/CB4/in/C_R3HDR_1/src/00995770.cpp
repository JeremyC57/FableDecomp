// CDataInputStream::ReadDateAndTime() -- reads a CDateAndTime (a long year, four bytes and two words) and returns it by value
// Leaf: ?ReadDateAndTime@CDataInputStream@@QAE?AVCDateAndTime@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00995770, 629 bytes, `ret 4` (the hidden result pointer).
// Name: Ego_r.pdb 0x00AFD6B0 and FableWin.pdb 0x03082430, public. Callees: CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long)
//   @ 0x00993CA0 when the current chunk is short, CDateAndTime::CDateAndTime(long, unsigned long x6) @ 0x009E9A70.
// Shape: seven inlined reads; each byte and word goes through one shared frame word and is widened into its own unsigned long local; the
//   result is constructed straight into the hidden pointer.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM_READDATEANDTIME
#include "engine/CDataInputStream.h"
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CDATEANDTIME_FIELDS_CTOR
#include "engine/CDateAndTime.h"

CDateAndTime CDataInputStream::ReadDateAndTime()
{
    long year = ReadSLONG();
    unsigned long month = ReadUBYTE();
    unsigned long day = ReadUBYTE();
    unsigned long hour = ReadUBYTE();
    unsigned long minute = ReadUBYTE();
    unsigned long second = ReadUWORD();
    unsigned long milliseconds = ReadUWORD();
    return CDateAndTime(year, month, day, hour, minute, second, milliseconds);
}
