// CDataOutputStream::WritePixelFormat(const CPixelFormat& format) -- the 6-byte description of the format
// Leaf: ?WritePixelFormat@CDataOutputStream@@QAEXABVCPixelFormat@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00993F60, length 41 bytes.
// Callees: CPixelFormat::GetInit @ 0x009E3870 (returned through a hidden pointer), then the stream's virtual slot 4, Write(const void*, long).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEPIXELFORMAT_ONE
#define FABLE_RETAIL_CPIXELFORMAT_FLAT_GETINIT
#include "engine/CDataOutputStream.h"
#include "engine/CPixelFormat.h"
#include "engine/CPixelFormatInit.h"

void CDataOutputStream::WritePixelFormat(const CPixelFormat& format)
{
    CPixelFormatInit init = format.GetInit();
    Write(&init, sizeof(init));
}
