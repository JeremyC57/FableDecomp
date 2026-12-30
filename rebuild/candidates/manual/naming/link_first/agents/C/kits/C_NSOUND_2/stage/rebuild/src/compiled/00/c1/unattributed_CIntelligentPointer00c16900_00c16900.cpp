// Leaf: ??0PKCWideString@@QAE@ABV0@@Z
// Flags: /EHsc
// PKCWideString::PKCWideString(const PKCWideString& other) -- an empty array, then Assign(other.GetText()).
// Naming (R1, 2026-12-24): the self was ??0CIntelligentPointer_00c16900@@QAE@ABU0@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16900, length 77 bytes. Built under /EHsc.
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#include "libpk/PKCWideString.h"
PKCWideString::PKCWideString(const PKCWideString& other)
{
    Assign(other.GetText());
}
