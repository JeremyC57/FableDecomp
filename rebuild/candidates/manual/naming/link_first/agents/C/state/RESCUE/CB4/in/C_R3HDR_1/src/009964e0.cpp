// CDataInputStream::CopyTo(CDataOutputStream& output, unsigned long length) -- copies the bytes at most 64 KiB at a time through a zero-filled byte vector
// Leaf: ?CopyTo@CDataInputStream@@QAEXAAVCDataOutputStream@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009964E0, length 295 bytes, `ret 8`.
// Identity: Ego_r.pdb 0x00AFE620 / FableWin.pdb 0x030824F0. Callees: malloc 0x00BFEA0E, free 0x00BFEA14,
// CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) 0x00993CA0, the output stream's Write (slot 4).
// Shape: `&buffer.front()` for a vector that is not empty; the empty case uses the address of the vector itself.
#include "fable_compiler.h"
#include <string.h>
#pragma intrinsic(memcpy, memset)
#include "fable_string.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM_COPYTO
#include "engine/CDataInputStream.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"

template<class T> inline T Min(T a, T b) { return a < b ? a : b; }

void CDataInputStream::CopyTo(CDataOutputStream& output, unsigned long length)
{
    std::vector<unsigned char> buffer(Min(length, 65536UL));
    while (length) {
        unsigned long count = length < buffer.size() ? length : buffer.size();
        Read(buffer.size() > 0 ? &buffer[0] : (unsigned char*)&buffer, count);
        output.Write(buffer.size() > 0 ? &buffer[0] : (unsigned char*)&buffer, count);
        length -= count;
    }
}
