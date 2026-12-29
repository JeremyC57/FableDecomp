// Leaf: ??0PKCWideString@@QAE@ABV0@@Z
// Flags: /O2 /Oy /W3 /EHsc
// PKCWideString::PKCWideString(const PKCWideString& other) -- EH-framed copy constructor: the array base zeroes its two words inline, then Assign(text of other) out of line (0x00C16800 / 0x00C16820)
// Naming: the self was ??0CIntelligentPointer_00c16900@@QAE@ABU0@@Z. The class is that of the landed destructor 0x00C167C0; its base is libpk's PKCAutoDeleteArray<unsigned short>,
//   whose destructor 0x00C169A0 the clean-up code 0x01211D52 calls. The two callees keep the names that their rows have.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16900, length 77 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; xor eax,eax ; mov [esp+4],esi ; mov [esi],eax ; mov [esi+4],eax ; mov ecx,[other] ; mov [esp+10h],eax ; call 0x00C16800 ; push eax ; mov ecx,esi ; call 0x00C16820 ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#include "libpk/PKCWideString.h"
#include "libpk/PKCWideString_00c16820.h"            // the landed spelling of the assignment on the same object

struct RG;
int __fastcall fn_00c16800(RG* string);   // 0x00C16800: the text of the string

PKCWideString::PKCWideString(const PKCWideString& other)
{
    ((PKCWideString_00c16820*)this)->Assign((const unsigned short*)fn_00c16800((RG*)&other));
}
