// PKCWideString::operator=(const PKCWideString& other) -- libpk wide string: assign the other string's text, return *this
// Leaf: ??4PKCWideString@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C16950, thiscall `ret 4`. Callees: GetText 0x00C16800, Assign 0x00C16820. Descriptive (libpk, no PDB).
#include "libpk/PKCWideString.h"

PKCWideString& PKCWideString::operator=(const PKCWideString& other)
{
    Assign(other.GetText());
    return *this;
}
