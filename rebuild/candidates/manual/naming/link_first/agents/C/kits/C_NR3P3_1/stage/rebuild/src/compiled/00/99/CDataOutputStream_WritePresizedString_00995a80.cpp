// CDataOutputStream::WritePresizedString(const CCharString& text) -- write the string's length as a 4-byte prefix, then its characters
// Leaf: ?WritePresizedString@CDataOutputStream@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00995A80, 86 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (probable): Ego_r.pdb ?WritePresizedString@CDataOutputStream@@QAEXABVCCharString@@@Z -- the one CDataOutputStream
//   string writer that prefixes the length; it sits between WriteStringNewLine 0x00995A20 and the landed
//   WriteNullTerminatedString 0x00995AE0.
// Callees: virtual slot 4 Write(const void*, long) twice; "" (0x0129AAF4, the empty literal of the null data block).
// Shape: the text into a named local first (the WriteStringNewLine form), the length into an unsigned long local handed to the
//   inline WriteULONG (its by-value parameter is homed in the dead `text` slot and stored after the `push 4`), then the
//   characters with a re-read length (second null test, the call duplicated in its arms). A plain `long` local whose address
//   is taken (or an inline WriteSLONG) sinks the store into both null-test arms.
// Layout: engine/CDataOutputStream.h, vptr +0, NewLine (CCharString) +4.
// Vtable (CMemoryDataOutputStream, 0x0129A788): slot 0 dtor, 1 SetPosition, 2 GetPosition, 3 Close, 4 Write(const void*, long).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
inline void CDataOutputStream::WriteULONG(unsigned long value) { Write(&value, sizeof(value)); }
void CDataOutputStream::WritePresizedString(const CCharString& text)
{
    const char* characters = text.GetAsCharArray();
    unsigned long length = text.GetLength();
    WriteULONG(length);
    Write(characters, text.GetLength());
}
