// PKCBufferedReader::Seek(long offset, ESeekOrigin origin) -- the reader's fseek: turn an offset relative to the current position (0), the end (1) or the start (2) into an absolute byte offset; false for an unknown origin or a negative result, else the absolute Seek 0x00C4AA40
// Leaf: ?Seek@PKCBufferedReader@@QAE_NJW4ESeekOrigin@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4AFD0, 58 bytes (+ int3 padding), thiscall, `ret 8`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 445 "0xC4AA20/0xC4AA30/0xC4AFD0/0xC4B890 = CStreamReader
//   Tell/GetSize/Seek/ReadBlock"):
//   - its callers are libpk's vorbisfile I/O (0x00C89C8E, and 0x00C8C8DD / 0x00C8C9BA, each followed by Tell 0x00C4AA20):
//     the fseek of the ov_callbacks-less vorbisfile, on the COggVorbisStream's reader (+4);
//   - `this` is PKCBufferedReader (vtable 0x012B8458; the constructor 0x00C4B300 and the absolute seek 0x00C4AA40 name
//     `.\PKCBufferedReader.cpp`); the end case uses the size +0x20 that GetSize 0x00C4AA30 returns, the current case the
//     position Tell 0x00C4AA20 computes (first resident block +0x24 times the block size +8, plus the in-window position
//     +0x30).
//   The manifest's ConvertOffsetToAbsolute is a guess (forge-autoname2); the function ends in the seek itself.
// Shape: `sub eax,0 ; je ; dec eax ; je ; dec eax ; jne default` is the 3-case switch; the current-position and end cases
//   share the `add eax,offset` tail, the start case takes the offset as is; `test eax,eax ; jge` is `absolute < 0`.
#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_MEMBERS
#define FABLE_RETAIL_PKCBUFFEREDREADER_STREAM
#include "libpk/PKCBufferedReader.h"

bool PKCBufferedReader::Seek(long offset, ESeekOrigin origin)
{
    long absolute;
    switch (origin) {
    case SEEK_ORIGIN_CURRENT:
        absolute = m_firstBlock * m_blockSize + m_position + offset;
        break;
    case SEEK_ORIGIN_END:
        absolute = m_size + offset;
        break;
    case SEEK_ORIGIN_START:
        absolute = offset;
        break;
    default:
        return false;
    }
    if (absolute < 0)
        return false;
    return Seek((unsigned long)absolute);
}
