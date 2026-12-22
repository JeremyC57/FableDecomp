// Leaf: ??0CIntelligentPointer_00c16900@@QAE@ABU0@@Z
// Flags: /O2 /Oy /W3 /EHsc
// CIntelligentPointer_00c16900::CIntelligentPointer_00c16900(const CIntelligentPointer_00c16900&) -- EH-framed copy constructor: the base zeroes its two pointers inline, then Set(other.Get()) out of line (@ 0x00C16800 / 0x00C16820)
// Name: the base is libpk's PKCAutoDeleteArray<unsigned short>, whose destructor 0x00C169A0 the clean-up code calls.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16900, oracle length 80 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; xor eax,eax ; mov [esp+4],esi ; mov [esi],eax ; mov [esi+4],eax ; mov ecx,[other] ; mov [esp+10h],eax ; call Get ; push eax ; mov ecx,esi ; call Set ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// The intelligent-pointer base (two pointers, zeroed by its inline constructor; its destructor is
// out of line, so EH state 0 is entered once it exists) then the body resolves the other pointer's
// thing out of line and Sets it. The manifest label (`operator=`) is propagated; the class is
// named by address.
class CThing;
#define FABLE_RETAIL_PKCAUTODELETEARRAY_DTOR_DECL    // 0x00C169A0 for unsigned short
#include "libpk/PKCAutoDeleteArray.h"
#include "libpk/PKCWideString_00c16820.h"            // the landed spelling of the assignment on the same object

struct RG;
int __fastcall fn_00c16800(RG* string);   // 0x00C16800: the text of the string
struct CIntelligentPointer_00c16900 : PKCAutoDeleteArray<unsigned short> {
    CIntelligentPointer_00c16900(const CIntelligentPointer_00c16900& other);
};

CIntelligentPointer_00c16900::CIntelligentPointer_00c16900(const CIntelligentPointer_00c16900& other)
{
    ((PKCWideString_00c16820*)this)->Assign((const unsigned short*)fn_00c16800((RG*)&other));
}