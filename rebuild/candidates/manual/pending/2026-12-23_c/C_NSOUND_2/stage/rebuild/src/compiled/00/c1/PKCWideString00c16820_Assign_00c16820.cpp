// Leaf: ?Assign@PKCWideString@@QAEXPBG@Z
// PKCWideString::Assign(const unsigned short* text) -- copies a wide string into the PKCAutoDeleteArray character buffer: resizes it to length+1 when the size differs, block-copies the characters and writes the terminator (a null text becomes the empty string)
// Naming (kit R1_LIBRARY_NAMES, 2026-12-24): the self was ?Assign@PKCWideString_00c16820@@QAEXPBG@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16820, 108 bytes (+ int3 padding), __fastcall `ret 4`.
// Identity: a libpk wide string over a PKCAutoDeleteArray<wchar_t> at +0 (data +0, count +4; Resize @ 0x00C169D0, the
//   bounds-checked operator[] @ 0x00C16B10 logs "PKCAutoDeleteArray.h(77)" on overflow). Callers: the wide-string
//   constructor 0x00C168C0 (zeroes both words, then Assign) and the assignment forms 0x00C16934 / 0x00C1695F /
//   0x00C16978. Callee: MSVCR71 wcslen (import 0x01440084).
// Shape: `text ? wcslen(text) : 0` keeps the length in ebx; memcpy is the intrinsic (`shr ecx,2 ; rep movsd ; and ecx,3
//   ; rep movsb`) whose byte count is computed before the operator[] call and parked in the dead text slot; edi is
//   pushed only around the copy.
// Label correction: the catalog's `CDefString_SetFromWide` is propagated (no CDefString here); descriptive names.
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const unsigned short* text);   // 0x01440084
extern "C" void* __cdecl memcpy(void* dest, const void* source, unsigned int count);
#pragma function(wcslen)
#pragma intrinsic(memcpy)

#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#include "libpk/PKCWideString.h"

void PKCWideString::Assign(const unsigned short* text)
{
    unsigned long length = text ? wcslen(text) : 0;
    if (length + 1 != Count)
        Resize(length + 1);
    if (length)
        memcpy(&(*this)[0], text, length * sizeof(unsigned short));
    (*this)[length] = 0;
}
