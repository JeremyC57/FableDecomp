// CDataOutputStream::WriteStringNewLine(const CCharString& text) -- write the string's characters, then the stream's NewLine string
// Leaf: ?WriteStringNewLine@CDataOutputStream@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00995A20, 88 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (probable): Ego_r.pdb ?WriteStringNewLine@CDataOutputStream@@QAEXABVCCharString@@@Z, the one CDataOutputStream string
//   writer that appends the NewLine member (+0x04); it sits beside WritePresizedString 0x00995A80 and the landed
//   WriteNullTerminatedString 0x00995AE0.
// Callees: virtual slot 4 Write(const void*, long) twice; "" (0x0129AAF4, the empty literal of the null data block).
// Shape: each string's text is read into a named local before the call that also takes its length (both inline accessors):
//   for the argument VC7.1 merges the two null tests into one and moves the null arm (`xor eax,eax`) out of line; for the
//   member NewLine it tests twice and duplicates the call in the length arms. Without the named locals the length is
//   computed first (right-to-left) and the blocks fall in another order (the 2026-10-14 "null arm out of line" park).
// Layout: engine/CDataOutputStream.h, vptr +0, NewLine (CCharString) +4.
// Vtable (CMemoryDataOutputStream, 0x0129A788): slot 0 dtor, 1 SetPosition, 2 GetPosition, 3 Close, 4 Write(const void*, long).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"

void CDataOutputStream::WriteStringNewLine(const CCharString& text)
{
    const char* characters = text.GetAsCharArray();
    Write(characters, text.GetLength());
    const char* newLine = NewLine.GetAsCharArray();
    Write(newLine, NewLine.GetLength());
}
