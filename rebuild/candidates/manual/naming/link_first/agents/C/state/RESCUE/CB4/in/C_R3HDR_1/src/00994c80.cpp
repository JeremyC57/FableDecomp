// CDataInputStream::ReadNullTerminatedString() -- reads bytes one at a time until a zero byte, appends each to a string and returns it by value
// Leaf: ?ReadNullTerminatedString@CDataInputStream@@UAE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00994C80, 149 bytes (`ret 4`: the hidden result pointer); virtual, in the class tables at
//   0x0129A6C8, 0x0129A740 and 0x0129A770.
// Name: Ego_r.pdb 0x00AFCD20 and FableWin.pdb 0x03081CA0, public virtual.
// Callees: CCharString::CCharString() @ 0x0099E4B0, CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) @ 0x00993CA0 when the
//   current chunk is empty, CCharString::operator+=(char) @ 0x0099F180, CCharString::CCharString(const CCharString&) @ 0x0099EC30,
//   CCharString::~CCharString() @ 0x0099EAE0.
// Shape: the character is an uninitialised local (an out-of-range read leaves it as it was); the string is a named local, copied into the
//   hidden result at the end and then destroyed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#include "fable_string.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#include "engine/CDataInputStream.h"

CCharString CDataInputStream::ReadNullTerminatedString()
{
    CCharString text;
    for (;;) {
        char c;
        Read(&c, 1);
        if (c == 0)
            break;
        text += c;
    }
    return text;
}
