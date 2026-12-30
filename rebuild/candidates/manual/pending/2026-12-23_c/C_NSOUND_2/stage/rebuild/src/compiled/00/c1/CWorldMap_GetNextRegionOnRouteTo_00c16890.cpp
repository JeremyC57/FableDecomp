// PKCWideString::operator const unsigned short*() const -- a jump to GetText 0x00C16800.
// Leaf: ??BPKCWideString@@QBEPBGXZ
// Naming (R1, 2026-12-24): the self was _ForwardCall_00c16890.
// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name), after the C++ conversion that its callers write.
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#include "libpk/PKCWideString.h"

PKCWideString::operator const unsigned short*() const
{
    return GetText();
}
