// PKCWideString::PKCWideString(const unsigned short* text) -- both words of the array zero, then the text assigned (Assign 0x00C16820)
// Leaf: ??0PKCWideString@@QAE@PBG@Z
// Flags: /O2 /Oy /W3 /EHsc
// Name: descriptive (libpk has no PDB or RTTI). The constructor of 0x00C16900 from a text: the same zeroed array, the same Assign, and the destructor 0x00C169A0 of the array in
//   its clean-up code. No direct call in Fable.exe leads here; the manifest label is propagated.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C168B0, 70 bytes (+ int3 padding). Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; xor eax,eax ; mov [esp+4],esi ; mov [esi],eax ; mov [esi+4],eax ; mov [esp+10h],eax ; mov eax,[text] ; push eax ; call Assign ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// Shape: the array constructor is expanded, its destructor is out of line, so EH state 0 begins with the array; the zero is shared with the state store.
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_CTOR
#include "libpk/PKCWideString.h"

PKCWideString::PKCWideString(const unsigned short* text)
{
    Assign(text);
}
