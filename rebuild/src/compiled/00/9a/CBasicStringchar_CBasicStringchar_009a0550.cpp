// CBasicString<char>::CBasicString(unsigned long length, char fill) -- empty header, fast-extend on, then SetString(length, fill)
// Leaf: ??0?$CBasicString@D@@QAE@KD@Z
// Name: FableWin.pdb 0x02F64EF0. Retail: Fable.exe @ 0x009A0550, 59 bytes. Callee: SetString(unsigned long, char) @ 0x009A0390.
// The body is the inline constructor of the shared header; this row is its out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_FILL
#include "fable_string.h"
template CBasicString<char>::CBasicString(unsigned long, char);
