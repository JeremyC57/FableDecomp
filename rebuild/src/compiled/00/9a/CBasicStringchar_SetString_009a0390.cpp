// CBasicString<char>::SetString(unsigned long length, char fill) -- replace the text by `length` copies of `fill`, terminated and padded with zeros to a multiple of 4
// Leaf: ?SetString@?$CBasicString@D@@IAEXKD@Z
// Name: FableWin.pdb 0x02F652A0 and Ego_r.pdb 0x00AFB900 (protected). Its twin over a text is 0x009A0300.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_FILL
#include "fable_string.h"
#include <string.h>
void* __cdecl operator new[](unsigned int);
void __cdecl operator delete[](void*);
template<> void CBasicString<char>::SetString(unsigned long length, char fill)
{
    if (PData) {
        delete[] PData;
        PData = 0;
    }
    unsigned long size = (length + 4) & ~3UL;
    char* allocated = static_cast<char*>(::operator new[](size));
    PData = allocated;
    DataLength = size;
    for (unsigned long i = 0; i < length; ++i)
        allocated[i] = fill;
    PData[length] = 0;
    StringLength = length;
    PData[length] = 0;
    unsigned long start = StringLength + 1;
    unsigned long end = (start + 3) & ~3UL;
    memset(PData + start, 0, end - start);
}
