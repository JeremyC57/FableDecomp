// CCharStringData::CCharStringData(long length, char fill) -- a string block of `length` copies of `fill` with one reference
// Leaf: ??0CCharStringData@@QAE@JD@Z
// Name: FableWin.pdb 0x02F64E30. Retail: Fable.exe @ 0x009A07A0, 64 bytes, `ret 8`. Callee: CBasicString<char>::SetString(unsigned long, char)
//   @ 0x009A0390; the CBasicString<char> constructor (0x009A0550) is expanded, then NoRefs (+0xd) = 1.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_FILL
#define FABLE_RETAIL_CCHARSTRINGDATA_FILL_CTOR_OUTOFLINE
#include "fable_string.h"
CCharStringData::CCharStringData(long length, char fill) : Data(length, fill), NoRefs(1)
{
}
