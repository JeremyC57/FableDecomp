#include "rebuild_abi.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// Leaf: @FableDestVal_0098cec0@4

// _Dest_val<std::allocator<...>,...> @ 0x0098cec0
// Destructor forwarder: destroys the embedded member at +0x4, then
// tail-jumps to the base/next destructor with this in ecx. Shape:
//   push esi; mov esi,ecx; lea ecx,[esi+0x4]; call member_dtor;
//   mov ecx,esi; pop esi; jmp base_dtor.
struct FableDestHost_0098cec0 {
    CCharString m_0;   // +0x0
    CCharString m_4;   // +0x4
};


extern "C" void FABLE_FASTCALL FableDestVal_0098cec0(FableDestHost_0098cec0* self)
{
    self->m_4.~CCharString();
    self->m_0.~CCharString();
}
