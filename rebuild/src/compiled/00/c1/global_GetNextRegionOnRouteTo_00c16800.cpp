// PKCWideString::GetText() const -- the characters to read: 0 when the array is empty, else the address of element 0 through the checked index 0x00C16B10.
// Leaf: ?GetText@PKCWideString@@QBEPBGXZ
// Naming (R1, 2026-12-24): the self was ?fn_00c16800@@YIHPAURG@@@Z.
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#include "libpk/PKCWideString.h"

const unsigned short* PKCWideString::GetText() const
{
    if (Count == 0)
        return 0;
    return &const_cast<PKCWideString&>(*this)[0];
}
