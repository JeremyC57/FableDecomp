// Create_00c56cd0() -- EH-framed `new CDerived` (0x88 bytes through the class operator new @ 0x00C3C360): the out-of-line base constructor @ 0x00C72600 then the derived vtable (0x012B8D48) stored inline; the block stays in the frame for the operator-delete funclet
// Leaf: ?Create_00c56cd0@@YAPAUCDerived_00c56cd0@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56CD0, oracle length 83 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; push 88h ; call operator new ; mov esi,eax ; add esp,4 ; mov [esp+4],esi ; xor eax,eax ; cmp esi,eax ; mov [esp+10h],eax ; je null ; mov ecx,esi ; call CBase::CBase ; mov dword ptr [esi],offset vtable ; null: mov eax,esi ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// A factory whose derived class has an inline empty constructor over an out-of-line base
// constructor (the base's own vtable store is dead and dropped, the derived vtable is stored after
// the call). The class's own operator new/delete are used (EH state 0 covers the constructor; the
// funclet frees the block through operator delete). The manifest label (`Alloc`) is propagated;
// the classes are named by address.
// NFB27 run oal (calls-only port; the self and the stand-in derived class are unchanged): the base class is engine/CSalOpenALVoice.h's
//   CSalOpenALVoice (0x88 bytes), so the base-constructor call spells ??0CSalOpenALVoice@@QAE@XZ (0x00C72600; was ??0CBase_00c56cd0@@QAE@XZ) and the allocation / funclet release spell _CodaMalloc / _CodaFree through the inline CCodaObjectBase operators (was ??2CDerived_00c56cd0@@SAPAXI@Z). T3 rename2 holds the row's self; this port does not touch it. The
//   stand-in vftable this TU emits carries the CSalOpenALVoice-level slot names (flag F-NFB27-1).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"

struct CDerived_00c56cd0 : CSalOpenALVoice {
    CDerived_00c56cd0() { }
};

CDerived_00c56cd0* Create_00c56cd0()
{
    return new CDerived_00c56cd0;
}
