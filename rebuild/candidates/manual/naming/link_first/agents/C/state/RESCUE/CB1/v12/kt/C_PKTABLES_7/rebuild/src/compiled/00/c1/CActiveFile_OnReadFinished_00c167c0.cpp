// PKCWideString::~PKCWideString() -- the array member (its own destructor stands at 0x00C169A0) expanded: free the text and clear the pointer.
// Leaf: ??1PKCWideString@@QAE@XZ
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?ReleaseAndFreeBuffer_00c167c0@@YIXPAUCActiveFile@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C167C0.
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_DTOR
#include "libpk/PKCWideString.h"

PKCWideString::~PKCWideString()
{
}
