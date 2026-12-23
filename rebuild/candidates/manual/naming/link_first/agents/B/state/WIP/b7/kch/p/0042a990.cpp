// CCharString::operator<(const CCharString& other) const -- text order: equal data pointers are not less, an empty string sorts first,
// otherwise CBasicString<char>::operator< on the two texts. Not the order of CCharString::FastCompare 0x009E6530 (length and words).
// Leaf: ??MCCharString@@QBE_NABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042A990, 39 bytes, __thiscall, `ret 4`, tail jump to 0x00429950.
// Name: FableWin.pdb ??MCCharString@@QBE_NABV0@@Z (0x018F25B0). Nothing in Fable.exe calls or stores this address: retail expands the inline
// member at its uses (std::less<CCharString> 0x0042AAB3), and this is the compiler's out-of-line copy, on a 16-byte boundary after padding.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#include "fable_string.h"

namespace {   // not retail code: taking the address makes the compiler emit the inline member; nothing calls this function
typedef bool (CCharString::*CCharStringLess)(const CCharString&) const;
CCharStringLess AddressOfCCharStringLess() { return &CCharString::operator<; }
}
