// Leaf: ??0CIntelligentPointer_00c168b0@@QAE@PAVCThing@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// CIntelligentPointer_00c168b0::CIntelligentPointer_00c168b0(CThing*) -- EH-framed constructor: the base zeroes its two pointers inline, then Set(thing) out of line (@ 0x00C16820)
// Name: the base is libpk's PKCAutoDeleteArray<unsigned short>, whose destructor 0x00C169A0 the clean-up code calls.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C168B0, oracle length 80 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; xor eax,eax ; mov [esp+4],esi ; mov [esi],eax ; mov [esi+4],eax ; mov [esp+10h],eax ; mov eax,[thing] ; push eax ; call Set ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// The intelligent-pointer base (two pointers, zeroed by its inline constructor; its destructor is
// out of line, so EH state 0 is entered once it exists -- the zero is shared with the state store)
// then the body calls the out-of-line Set with the argument. The manifest label (a persist-traits
// name) is propagated; the class is named by address.
class CThing;
#define FABLE_RETAIL_PKCAUTODELETEARRAY_DTOR_DECL    // 0x00C169A0 for unsigned short
#include "libpk/PKCAutoDeleteArray.h"
#include "libpk/PKCWideString_00c16820.h"            // the landed spelling of the assignment on the same object

struct CIntelligentPointer_00c168b0 : PKCAutoDeleteArray<unsigned short> {
    CIntelligentPointer_00c168b0(CThing* thing);
};

CIntelligentPointer_00c168b0::CIntelligentPointer_00c168b0(CThing* thing)
{
    ((PKCWideString_00c16820*)this)->Assign((const unsigned short*)thing);
}