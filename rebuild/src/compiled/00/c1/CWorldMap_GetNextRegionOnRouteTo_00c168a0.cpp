// PKCWideString::operator unsigned short*() -- a jump to GetBuffer 0x00C167E0.
// Leaf: ??BPKCWideString@@QAEPAGXZ
// Naming (R1, 2026-12-24): the self was _ForwardCall_00c168a0.
// Name: descriptive (libpk has no PDB or RTTI; GameCODA 2.10 SDK searched: no name), the pair to 0x00C16890.
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#include "libpk/PKCWideString.h"

PKCWideString::operator unsigned short*()
{
    return GetBuffer();
}
