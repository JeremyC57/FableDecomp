// PKCWideString::GetBuffer() -- the characters to write to: 0 when the array is empty, else the address of element 0 through the checked index 0x00C16B10.
// Leaf: ?GetBuffer@PKCWideString@@QAEPAGXZ
// Naming (R1, 2026-12-24): the self was ?fn_00c167e0@@YIHPAURG@@@Z.
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#include "libpk/PKCWideString.h"

unsigned short* PKCWideString::GetBuffer()
{
    if (Count == 0)
        return 0;
    return &(*this)[0];
}
